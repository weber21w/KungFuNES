"""Run the NES rescue and ending, then convert the output to Uzebox tiles."""

from dataclasses import dataclass
from itertools import groupby
from pathlib import Path
from tempfile import TemporaryDirectory

import numpy as np

from build_attract_state import ROOT, run_fceux
from extract_nes import decode_tile
from nes_player_reference import reference_rom

SKY = 0xd9
WHITE = 0xfcfcfc
SCENE_HEIGHT = {"rescue3": 176, "ending": 152}
# The RGB keys are FCEUX's default NTSC colors. The values are the
# established RGB332 stage and actor colors used by the port.
RGB332 = {
    0x000000: 0x00, 0x009400: 0x20, 0x5c94fc: SKY, 0xa8f0bc: 0xfd,
    0xd82800: 0x07, 0xfc9838: 0x67, 0xfcd8a8: 0xaf, WHITE: 0xf6,
    0x7c0800: 0x03, 0xe40058: 0x46, 0xfcbcb0: 0xaf, 0x0054b1: 0xfd,
    0x1b1269: 0x20, 0x9cfcf0: 0xfd,
}


@dataclass(frozen=True)
class SceneField:
    rgb: np.ndarray
    mode: int
    phase: int
    rendering: int
    clock: int
    caption: int
    laugh: int
    sprites: bytes

    def oam(self):
        return zip(self.sprites[0::4], self.sprites[1::4],
                   self.sprites[2::4], self.sprites[3::4])


def capture(name):
    height = SCENE_HEIGHT[name]
    with TemporaryDirectory(prefix="kungfu-scene-") as directory:
        work = Path(directory)
        config = work / ".fceux"
        config.mkdir()
        (config / "fceux.cfg").write_text("SDL.DrawInputAids = 0\nSDL.ClipSides = 0\n")
        output = work / "scene.bin"
        log = run_fceux(work, ROOT / "tools/capture_scenes.lua", timeout=90,
                        variables={"KUNGFU_SCENE": name,
                                   "KUNGFU_SCENE_CAPTURE": str(output)})
        if not output.is_file():
            raise RuntimeError(f"FCEUX did not capture {name}\n{log}")
        data = output.read_bytes()
    raster_size = height * 256 * 4
    field_size = raster_size + 6 + (0x280 - 0x218)
    if not data or len(data) % field_size:
        raise ValueError(f"Incomplete {name} scene capture\n{log}")
    fields = []
    for offset in range(0, len(data), field_size):
        rgb = np.frombuffer(data, dtype=">u4", count=height * 256,
                            offset=offset).reshape(height, 256)
        meta = offset + raster_size
        fields.append(SceneField(rgb, *data[meta:meta + 6],
                                 data[meta + 6:offset + field_size]))
    if fields[-1].mode != 1:
        raise ValueError(f"NES did not return to the round intro after {name}")
    return fields


def quantize(rgb, colors):
    result = np.empty(rgb.shape, dtype=np.uint8)
    for value in np.unique(rgb):
        try:
            level = colors[int(value)]
        except KeyError as error:
            raise ValueError(f"Unexpected NES capture color #{value:06x}") from error
        result[rgb == value] = level
    return result


def draw_sylvia(pixels, field):
    chr_data = reference_rom()[2]
    for top, tile, attributes, x in field.oam():
        # $BB48 and $B2C8 emit Sylvia's palette-three sprite columns.
        if not (0xcc <= tile <= 0xd8) or top >= 224:
            continue
        if attributes != 3:
            raise ValueError("Unexpected Sylvia sprite attributes")
        pattern = decode_tile(chr_data[16 * tile:16 * (tile + 1)])
        palette = (0, 0xaf, 0x46, 0x03)
        for index, level in enumerate(pattern):
            row, col = divmod(index, 8)
            if level and x + col < 256:
                pixels[top + 1 - 72 + row, x + col] = palette[level]


def sparkle(field):
    return next(((y + 1 - 72, x) for y, tile, _, x in field.oam()
                 if tile == 0xf5 and y < 224), None)


def rescue_frames(fields):
    for field in fields[1:]:
        pixels = quantize(field.rgb, RGB332)
        # The compact port omits the original status text above the scene.
        pixels[:8] = SKY
        yield pixels


def ending_frames(fields, pan_end, tally, credits, caption_change):
    stage = RGB332 | {0xd82800: 0x0e, 0xfcd8a8: 0xb7}
    for tick, field in enumerate(fields[:-1]):
        if tick < pan_end:
            pixels = quantize(field.rgb, stage)
            draw_sylvia(pixels, field)
        elif tick < tally:
            index = tick + 1 if fields[tick + 1].phase == 7 else tick
            pixels = quantize(fields[index].rgb, stage)
        elif tick < credits:
            # The Uzebox tallies the live time and health over this panel.
            pixels = quantize(fields[tally + 1].rgb, stage)
        elif tick < credits + 2:
            pixels = np.full(field.rgb.shape, SKY, dtype=np.uint8)
            draw_sylvia(pixels, field)
        else:
            # Present the first panel as soon as its PPU initialization
            # completes. Later edits land on the following displayed field.
            index = max(tick + 1, credits + 4)
            if tick == caption_change:
                index = tick
            source = fields[index]
            pixels = quantize(source.rgb, RGB332)
            # The captions use full white above the actors.
            text = source.rgb[:77] == WHITE
            pixels[:77][text] = 255
            marker = sparkle(fields[index - 1])
            if marker:
                y, x = marker
                cell = pixels[y:y + 8, x:x + 8]
                if tick == caption_change:
                    # Remove the old caption's sparkle cell before the next title.
                    cell[:] = SKY
                else:
                    cell[cell == 255] = RGB332[WHITE]
        yield pixels


def scene_source(name):
    fields = capture(name)
    if name == "rescue3":
        # The port queues the laugh one field before its audio wait.
        cues = {index - 1: 16 for index, field in enumerate(fields) if field.laugh}
        if len(cues) != 9:
            raise ValueError(f"Expected nine NES intermission laughs, got {len(cues)}")
        reset = next(i for i, field in enumerate(fields) if field.rendering)
        cues[reset] = cues.get(reset, 0) | 64
        frames, tally = rescue_frames(fields), None
    else:
        pan_end = next(i for i, field in enumerate(fields) if field.phase == 7)
        tally = next(i for i, field in enumerate(fields) if field.phase == 8) + 1
        credits = next(i for i, field in enumerate(fields) if field.mode == 6) + 1
        reset = next(i for i in range(credits, len(fields)) if fields[i].clock == 0)
        caption = next(i for i in range(reset, len(fields)) if fields[i].caption == 1)
        cues = {pan_end: 4, credits: 32, reset: 64}
        frames = ending_frames(fields, pan_end, tally, credits, caption)
    return frames, cues, tally


def scene_timeline(name):
    frames, cues, tally = scene_source(name)
    # Coalesce identical fields before inserting audio and RNG events.
    def cells(frame):
        return tuple(tile.tobytes() for row in frame.reshape(-1, 8, 32, 8)
                     for tile in row.transpose(1, 0, 2))

    tick = 0
    for tiles, run in groupby(map(cells, frames)):
        stop = tick + sum(1 for _ in run)
        cuts = sorted({tick, stop, *(cue for cue in cues if tick < cue < stop)})
        for start, end in zip(cuts, cuts[1:]):
            yield tiles, end - start, start, cues.get(start, 0), start == tally
        tick = stop
