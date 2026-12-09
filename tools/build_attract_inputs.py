"""Extract the NES attract controller runs for the native AVR replay."""

from build_attract_state import ROOT
from nes_player_reference import reference_rom


def demo_runs():
    prg = reference_rom()[1]
    masks = prg[0x184:0x1ee]
    durations = prg[0x1ee:0x1ee + len(masks)]
    # Entry zero is the original player's startup sentinel.
    for mask, duration in zip(masks[1:], durations[1:]):
        if duration == 0:
            return
        yield mask, duration
    raise ValueError("Missing NES demo input terminator")


def uzebox_pad(nes_mask):
    directions = int(f"{nes_mask & 0x3f:08b}"[::-1], 2)
    return directions | ((nes_mask & 0x80) << 1) | ((nes_mask & 0x40) >> 6)


if __name__ == "__main__":
    lines = []
    for mask, duration in demo_runs():
        pad = uzebox_pad(mask)
        # Use the unused Y bit to carry SNES A in each one-byte mask.
        if pad & ~0x1f1 or pad & 2:
            raise ValueError("Attract input uses an unsupported button")
        lines.append(f"\t.byte {((pad & 255) | ((pad >> 8) << 1))},{duration}")
    if len(lines) > 127:
        raise ValueError("Attract input table exceeds its byte index")
    lines.append("\t.byte 0,0")
    (ROOT / ".build/attract-inputs.inc").write_text("\n".join(lines) + "\n")
