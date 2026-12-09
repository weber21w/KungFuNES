# Kung Fu

- Build from the project root with `make`. Production gameplay is the
  assembly in `gameplay/`. Audio, asset loading, and local kernel helpers
  are assembly in `audio/` and `kernel/`. Keep runtime changes in assembly
  and intermediates in `.build/`.
- Deploy only `default/KungFu.uze`. Keep the packrom dependency
  concatenated after the padded program. Keep `default/` free of
  intermediates, sidecars, emulator output and alternate binaries.
- Never disable interrupts for audio or SPI synchronization. Observe a
  fresh HSYNC and use its guarded bus window. Preserve the 1820-clock
  normal line period and the 1440-cycle working window.
- The game uses 55 RAM tiles and a 256×168 gameplay viewport. The
  first-floor posts use ROM tiles. The hidden last map row provides
  temporary sprite scratch and must be restored before use as a map.
- Preserve prior-field gameplay input, the combat-before-animation order
  and EEPROM-free startup. The asset contract protects assembly offsets.
