"""Decode floor-one post artwork from the NES stage initializer."""

from extract_nes import decode_tile
from nes_player_reference import reference_rom


def ppu_updates(prg, address):
    """Yield the VRAM writes encoded for the ROM's $DB3E routine."""
    cursor = address - 0x8000
    while prg[cursor]:
        high, low, command = prg[cursor:cursor + 3]
        cursor += 3
        count = command & 0x3f or 64
        stride = 32 if command & 0x80 else 1
        repeat = bool(command & 0x40)
        target = high << 8 | low
        for i in range(count):
            yield target + i * stride, prg[cursor if repeat else cursor + i]
        cursor += 1 if repeat else count


def floor_one_post_rows():
    _, prg, chr_data, _ = reference_rom()
    # $8563 selects PPU command 7 for the first floor. The NMI resolves
    # its address through the low and high pointer tables at $8056/$80A5.
    command = 7
    address = prg[0x56 + command] | prg[0xa5 + command] << 8
    nametable = dict(ppu_updates(prg, address))
    palettes = dict(ppu_updates(prg, 0xdbb8))
    # The port displays the two post rows and one row of backdrop.
    # Its renderer addresses a 64-pixel repeat for each band.
    width = 8
    rgb332 = {0x22: 217, 0x0f: 0, 0x16: 14, 0x37: 183}
    for row in range(26, 29):
        patterns = [nametable[0x2000 + row * 32 + col] for col in range(32)]
        if patterns != patterns[:width] * (32 // width):
            raise ValueError(f"Floor-one nametable row {row} does not repeat every eight tiles")
        tiles = []
        for col, pattern in enumerate(patterns[:width]):
            attribute = nametable[0x23c0 + (row // 4) * 8 + col // 4]
            shift = (row & 2) * 2 + (col & 2)
            palette = (attribute >> shift) & 3
            colors = [rgb332[palettes[0x3f00 + palette * 4 + i]] for i in range(4)]
            start = 0x1000 + pattern * 16
            tiles.append(bytes(colors[i] for i in decode_tile(chr_data[start:start + 16])))
        yield [b"".join(tile[y * 8:(y + 1) * 8] for tile in tiles) for y in range(8)]
