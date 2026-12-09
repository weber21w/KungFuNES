# Prebuilt resource data

These checked-in build inputs let `make` compile the game without the
original NES ROM or an emulator:

- `voice-bank/voices.bin`: the combined audio, graphics, scenes, and rule
  data for SPI RAM; `voices.h` and `manifest.json` describe its layout.
- `4bpp-game/`: packed title/stage assembly, palette definitions, and cold
  and sparse sprite patterns.
- `audio-driver.inc`: native audio sequencer data.
- `attract-inputs.inc`: the attract demo controller stream.

The Makefile copies these files into `.build/` before assembling and
packing. Their layout must match `gameplay/asset-contract.json`.
`make regenerate` generates fresh intermediates from a locally supplied NES
ROM; it does not overwrite this checked-in snapshot.

These are build inputs, not separate runtime downloads. Deploy only the
resulting `default/KungFu.uze`, which embeds the complete SPI asset payload.
No original NES ROM is included here.
