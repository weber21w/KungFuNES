"""Build the Uzebox title and stage artwork from the original NES ROM."""

import argparse
from pathlib import Path

from extract_nes import ROOT, decode_tile, read_rom
from nes_staff_reference import call, cpu
from nes_stage_reference import ppu_updates

ROM_SHA256 = "ba57badd19db565481c5d9d7f86bfa0a919725a9661144d69925f501c9a0f4a1"
BLACK, SKY, WHITE = 0, 217, 246
RED, ORANGE, PEACH, GREEN = 14, 103, 183, 52

TITLE_COLORS = {
    0x0f: BLACK, 0x16: RED, 0x22: SKY, 0x27: ORANGE, 0x29: GREEN,
    0x30: WHITE, 0x37: PEACH,
}


class TileBank:
    def __init__(self):
        self.tiles = []
        self.indices = {}

    def append(self, tile):
        index = len(self.tiles)
        self.tiles.append(tile)
        self.indices.setdefault(tile, index)
        return index

    def intern(self, tile):
        if tile in self.indices:
            return self.indices[tile]
        return self.append(tile)


def patterns(chr_data):
    return [decode_tile(chr_data[i:i + 16]) for i in range(0, len(chr_data), 16)]


def recolor(pattern, palette):
    return bytes(palette[index] for index in pattern)


def title_artwork(prg, chr_tiles):
    # Mode 0 queues command $18. The two pointer tables index $DB3E streams.
    address = prg[0x56 + 0x18] | prg[0xa5 + 0x18] << 8
    nametable = dict(ppu_updates(prg, address))
    palette = dict(ppu_updates(prg, 0xdb90))
    canvas = bytearray(256 * 240)
    for row in range(30):
        for col in range(32):
            pattern = nametable.get(0x2000 + row * 32 + col, 0xfc)
            attribute = nametable.get(0x23c0 + (row // 4) * 8 + col // 4, 0)
            group = (attribute >> ((row & 2) * 2 + (col & 2))) & 3
            for i, pixel in enumerate(chr_tiles[256 + pattern]):
                y, x = divmod(i, 8)
                address = 0x3f00 + (4 * group + pixel if pixel else 0)
                canvas[(row * 8 + y) * 256 + col * 8 + x] = TITLE_COLORS[palette[address]]

    # The title initializer loads the menu cursor from $841B and the
    # Game A cursor Y from $80F4. Run the native dragon OAM builder too.
    cursor = bytes([prg[0xf4]]) + prg[0x41c:0x427]
    machine = cpu(prg)
    call(machine, 0x83ec)
    oam = cursor + bytes(machine.memory[0x228:0x270])
    for y0, pattern, attributes, x0 in reversed(list(zip(
            oam[::4], oam[1::4], oam[2::4], oam[3::4]))):
        for i, pixel in enumerate(chr_tiles[pattern]):
            if pixel == 0:
                continue
            y, x = divmod(i, 8)
            x = x0 + (7 - x if attributes & 0x40 else x)
            y = y0 + 1 + (7 - y if attributes & 0x80 else y)
            address = 0x3f10 + (attributes & 3) * 4 + pixel
            canvas[256 * y + x] = TITLE_COLORS[palette[address]]

    # The port viewport begins at NES scanline 23 and packs first-use tiles.
    bank = TileBank()
    title_map = []
    for y in range(23, 23 + 176, 8):
        for x in range(0, 256, 8):
            title_map.append(bank.intern(window(canvas, 256, x, y)))
    return canvas, bank.tiles, {"map_title": (32, 22, title_map)}


def window(canvas, stride, x, y):
    return b"".join(canvas[(y + row) * stride + x:(y + row) * stride + x + 8]
                    for row in range(8))


def shifted_tiles(tiles, fine):
    width = 8 * len(tiles)
    rows = [b"".join(tile[y * 8:y * 8 + 8] for tile in tiles) for y in range(8)]
    rows = [row[fine:] + row[:fine] for row in rows]
    band = b"".join(rows)
    return [window(band, width, x, 0) for x in range(0, width, 8)]


def stage_artwork(chr_tiles, title):
    bank = TileBank()
    for color in (SKY, BLACK, WHITE):
        bank.append(bytes([color]) * 64)

    def add_chr(pattern, palette):
        return bank.append(recolor(chr_tiles[pattern], palette))

    maps = {}
    # Preserve the stage bank's original slot order and fine-scroll phase.
    roof_colors = (BLACK, 253, 32, BLACK)
    roof = []
    for pattern in (0x14d, 0x125, 0x126):
        tile = recolor(chr_tiles[pattern], roof_colors)
        roof.extend(bank.append(shifted_tiles([tile], fine)[0]) for fine in range(8))
    maps["roof_scroll"] = 8, 3, roof
    decor = (BLACK, RED, PEACH, BLACK)
    edge = add_chr(0x127, decor)
    maps["ceiling_edge"] = 1, 1, [edge]
    left, post, right = (add_chr(pattern, decor) for pattern in (0x12d, 0x128, 0x12e))

    for name, base in (
        ("ceiling_decor_scroll", [left, post, right] + [0] * 5),
        ("ceiling_post_scroll", [0, post] + [0] * 6),
    ):
        phases = [[bank.intern(tile) for tile in shifted_tiles([bank.tiles[i] for i in base], fine)]
                  for fine in range(8)]
        # Every eight rows advances the origin by one whole tile.
        cells = [row[whole:] + row[:whole] for whole in range(8) for row in phases]
        maps[name] = 8, 64, [tile for row in cells for tile in row]

    maps["ceiling_bottom"] = 1, 1, [add_chr(0x127, (BLACK, RED, PEACH, PEACH))]
    floor = [add_chr(pattern, colors) for pattern, colors in (
        (0x127, (BLACK, SKY, ORANGE, SKY)), (0x12b, (BLACK, ORANGE, BLACK, BLACK)),
        (0x1d1, decor))]
    maps["floor_top"] = 1, 3, floor
    floor_decor = [left, right]
    for fine in range(1, 8):
        floor_decor.extend(bank.append(tile) for tile in shifted_tiles(
            [bank.tiles[left], bank.tiles[right]], fine))
    maps["floor_decor_scroll"] = 16, 1, floor_decor

    # Legacy three-column posts were part of the source bank. Stage HUD
    # assembly drops these 24 slots, but retain them for the artwork output.
    old_posts = [recolor(chr_tiles[p], colors) for p, colors in (
        (0x1f0, (SKY, RED, BLACK, BLACK)), (0x1f2, decor),
        (0x124, (SKY, RED, PEACH, BLACK)))]
    for fine in range(8):
        for tile in shifted_tiles(old_posts, fine):
            bank.append(tile)

    def glyphs(text, color):
        return [add_chr(256 + (ord(letter) - ord("A") + 10), (BLACK, color, BLACK, BLACK))
                for letter in text]

    def bars(color):
        slots = [add_chr(pattern, colors) for pattern, colors in (
            (0x128, (BLACK, WHITE, WHITE, color)), (0x187, (color, WHITE, WHITE, WHITE)),
            (0x191, (color, WHITE, WHITE, WHITE)), (0xe8, (color, BLACK, WHITE, BLACK)),
            (0x43, (WHITE, BLACK, color, color)), (0x137, (WHITE, color, color, color)))]
        slots.append(bank.append(bytes([color] * 7 + [WHITE]) * 8))
        slots.append(bank.append(bytes([color]) * 64))
        return slots

    player = glyphs("PLAYER", RED)
    player_bar = bars(RED)
    timer = glyphs("TIM", RED) + [player[4]]
    timer += [timer[0]] + glyphs("O", RED)
    life = add_chr(0x1d6, decor)
    life_marker = add_chr(0x114, (BLACK, WHITE, BLACK, BLACK))
    dragon = [bank.append(window(title, 256, x, 121)) for x in (209, 217)]
    a = recolor(chr_tiles[0x10a], (BLACK, WHITE, BLACK, BLACK))
    marker_a = bank.append(bytes(p for y in range(8) for p in a[y * 8:y * 8 + 8][::-1]))
    # Shape the old white B marker from the digit 8. The legacy marker
    # shares the seven-line digit proportions and right-hand lower bowl.
    marker_b = bytearray(shifted_tiles(
        [recolor(chr_tiles[0x108], (BLACK, WHITE, BLACK, BLACK))], 7)[0])
    for y in (0, 3, 6):
        marker_b[y * 8 + 1] = WHITE
        marker_b[y * 8 + 6] = WHITE
    marker_b = bank.append(bytes(marker_b))

    # Reuse the first E tile in the source HUD's ENEMY label.
    enemy = glyphs("EN", ORANGE)
    enemy += [enemy[0]] + glyphs("MY", ORANGE)
    enemy_bar = bars(ORANGE)
    digits = [add_chr(0x100 + digit, (BLACK, WHITE, BLACK, BLACK)) for digit in range(10)]
    hud_top = player + player_bar + timer + [player[0], life, life_marker] + dragon + [marker_a, marker_b]
    hud_bottom = enemy + enemy_bar + digits
    maps["hud_tiles"] = 32, 2, hud_top + [1] * (32 - len(hud_top)) + hud_bottom + [1] * (32 - len(hud_bottom))
    return bank.tiles, maps


def c_array(name, values, width):
    rows = [
        ",".join(str(value) for value in values[offset:offset + width]) + ","
        for offset in range(0, len(values), width)
    ]
    return [f"const unsigned char {name}[] PROGMEM ={{", *rows, "};"]


def write_bank(out, name, symbol, tiles, maps):
    lines = ["/* Generated by tools/build_artwork.py. */"]
    for map_name, (width, height, cells) in maps.items():
        if len(cells) != width * height or any(cell >= len(tiles) for cell in cells):
            raise ValueError(f"{map_name}: invalid dimensions or tile index")
        lines.extend((f"#define {map_name.upper()}_WIDTH {width}",
                      f"#define {map_name.upper()}_HEIGHT {height}"))
        lines.extend(c_array(map_name, [width, height, *cells], width))
    lines.append(f"#define {symbol.upper()}_SIZE {len(tiles)}")
    lines.extend(c_array(symbol, b"".join(tiles), 8))
    (out / f"{name}.inc").write_text("\n".join(lines) + "\n")
    print(f"Generated {name}.inc with {len(tiles)} tiles.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rom", type=Path, default=ROOT / "data/resources/Kung Fu (Japan, USA).nes")
    parser.add_argument("--out", type=Path, default=ROOT / "data")
    args = parser.parse_args()
    _, prg, chr_data, info = read_rom(args.rom)
    if info["sha256"] != ROM_SHA256:
        parser.error("the artwork generator requires the supported Japan/USA NES ROM revision")
    chr_tiles = patterns(chr_data)
    title, title_tiles, title_maps = title_artwork(prg, chr_tiles)
    stage_tiles, stage_maps = stage_artwork(chr_tiles, title)
    args.out.mkdir(parents=True, exist_ok=True)
    write_bank(args.out, "title", "titleTiles", title_tiles, title_maps)
    write_bank(args.out, "tiles", "stageTiles", stage_tiles, stage_maps)


if __name__ == "__main__":
    main()
