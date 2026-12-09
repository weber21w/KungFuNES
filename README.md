# Kung Fu for Uzebox

[Download the latest successful build: KungFu.uze](https://github.com/weber21w/KungFuNES/releases/latest/download/KungFu.uze)

Copy `default/KungFu.uze` to the SD card or open it in CUzeBox. The
padded ROM contains its entire asset bank and requires no companion files.

GitHub Actions rebuilds the UZE from source on each push to `main`, checks
the packaged assets, flash budget, memory layout, mixer timing and SPI
windows, and updates the release download after those checks pass. The
[release notes](https://github.com/weber21w/KungFuNES/releases/latest) identify
the exact source commit and SHA-256. If a build fails, the download retains
the previous successful build. The release download is the automatically
updated binary; the copy committed in `default/` is a source-tree snapshot.

## Build

To reproduce the release from a standalone checkout, install Git, GNU Make
4.3 or later, a host C++ compiler, Python 3 and the AVR toolchain (including
AVR Libc), then run:

```sh
git clone https://github.com/weber21w/KungFuNES.git
cd KungFuNES
python3 -S tools/build_release.py
```

This uses the bundled Uzebox source dependencies and prebuilt resource data,
builds packrom locally, and writes the single output `default/KungFu.uze`.
The original NES ROM and Python image/audio packages are not needed.

For development inside an existing Uzebox tree, use the following layout.
Check out this repository as `demos/KungFu` inside a Uzebox source tree.
The Makefile and video mode configuration use that directory name.

```sh
# From your Uzebox source tree:
git clone https://github.com/weber21w/KungFuNES.git demos/KungFu
cd demos/KungFu
make -j4
```

Normal builds use the checked-in data in `data/` and `data/prebuilt/`.
They do not require the original NES ROM, FCEUX, or the Python image/audio
packages. Install GNU Make 4.3 or later, the AVR toolchain (including AVR
Libc), Python 3, and the parent Uzebox tree's `bin/packrom`. The published
binary was built with `avr-gcc` 5.4.0; other versions may produce different
bytes or exceed the tight flash budget.

The result is `default/KungFu.uze`, with its asset bank concatenated after
the padded program. Deploy only that file. The prebuilt data files are
build inputs and do not go on the SD card separately.

To rebuild from scratch, run `make clean-build && make -j4`.
Build intermediates go in `.build/`; `make clean-build` keeps the final UZE.

## Regenerate resources from the NES ROM

The original NES ROM is not included or tracked. To regenerate all data,
place your own `Kung Fu (Japan, USA).nes` in `data/resources/`, install
NumPy, Pillow and py65, and run `make regenerate`. This explicitly rebuilds
all resources from the NES ROM instead of copying the prebuilt data.
`make REGENERATE_ASSETS=1` selects the same generators with normal
dependency checking. `make artwork` regenerates only the artwork inputs.

Regenerating the rescue and ending and running the replay checker require
FCEUX with Lua support (tested with 2.5.0).
Set `FCEUX=/path/to/fceux` if needed.
On Linux, an older FCEUX build that aborts in glibc's fortified
`realpath` requires a host C compiler (`HOSTCC`, default `cc`) for
the temporary compatibility library.

Gameplay lives in `gameplay/`, audio and asset loading in `audio/`,
and video scanout in `videoMode4bpp/`. All runtime code built by this
project uses AVR assembly, including the local kernel routines in `kernel/`.
The audio sequencer's data is staged as `.build/audio-driver.inc`.
The asset generators read the NES ROM and apply the port's display and
packing rules. The FCEUX compatibility shim is a host build tool written in C.

After building, the useful standalone checks are
`tools/check_tile55_layout.py`, `tools/check_voice_runtime.py`, and
`tools/check_foreground_spi_window.py`. Run them with Python 3.
`tools/check_hsync_emulator.py --emulator /path/to/cuzebox` requires a
CUzeBox build with the GPIO trace API. Pass `--unattended --fields 5000`
to measure sync through a complete idle attract cycle.

After `make`, run `python3 tools/check_native_attract.py` to check the
packaged ROM's unattended title-to-demo-to-title sequence in CUzeBox.
The replay uses the NES title difficulty and its separate attract spawn delay.
The checker compares Thomas's position, facing, health, posture, attacks,
and grapples, plus occupied regular enemy slots, enemy positions, and
knives at each gameplay tick. It writes `.build/native-attract/trace.json`
and exits with status 1 on divergence. Use `--fields` for a shorter replay
or `--emulator` to select a CUzeBox build with the debugger API. Use
`--boss-details` to also compare visible boss position and health,
`--score-details` for the running score, `--session-details` for
the stage timer, lives and dragon count, and `--spawn-debug` for
group timers and raw actor records.
The game initializes the attract RNG and collision phase at the first
demo input. An FM2 replay uses the Uzebox startup state by default.

To compare an FM2, pass `--movie /path/to/recording.fm2`. The checker
captures gameplay intervals from the NES and feeds their controller
inputs to the Uzebox without reloading state between rounds.
It aligns the gameplay intervals at their first field. The intro,
intermission, and ending durations are outside this comparison.
`--stop-at-divergence` ends the comparison at the first differing field.
Without it, the checker continues through later rounds while their
entrances remain reachable.
`--reference-ram` reuses a full FCEUX RAM capture of the same recording.

For boss input fuzzing, run
`python3 tools/check_boss_fuzz.py --boss boomerang --movie /path/to/philc-kungfu.fm2`
or select `--boss wizard`. The default windows start at NES field 4298
for the boomerang boss and 9950 for the wizard in the Phil TAS. Use `--start`
for another recording, `--seed` and `--ticks` for repeatable input sequences,
and `--out` for the diagnostic directory under `.build/`.
The harness replaces the NES controller value before its held-button latch
updates and restores Thomas to 48 HP before each simulation tick in both
emulators. Post-tick health and reactions are compared along with player,
enemy, boss, score, and timer state. Boss-specific checks include boomerang
flight, or the wizard phase, world position (including offscreen), detached
head position, and spell/enemy types.
`--sustain-boss`
also restores boss HP before each tick for an endurance run.
The debugger applies these changes to emulator RAM. The diagnostic report
and exact input stream are saved alongside the traces.

## Regenerate title and stage artwork

Run `make artwork`. The supported Japan/USA NES ROM is the only artwork
input. The title generator decodes the NES nametable and palette and runs
the native dragon sprite routine. It crops from scanline 23 and assigns
tile IDs in first-use order. The stage generator decodes CHR and applies
the port's fixed RGB332 palettes, HUD layout, and fine-scroll phases.
The floor-one posts also use the NES floor initializer's nametable writes
and attribute bytes. The build preserves the existing tile slots and
palette indices when packing the generated artwork for AVR flash and SPI RAM.

`make regenerate` derives the gameplay rule tables and the attract controller
runs from the NES ROM. The standard gameplay loop runs the demo and draws
its sprites. For the rescue and ending, the build boots the ROM in FCEUX,
sets up the preceding floor, and runs the NES scene code. It converts the
resulting fields to the port's palette and packs the tile edits and holds
into the SPI payload. Both scenes regenerate without an input movie or
an existing capture. The resulting `default/KungFu.uze` includes all runtime
assets.

The artwork target also regenerates the player, enemy, hazard, and clear
screen banks from NES patterns and frame data. All generated graphics
includes can be removed and rebuilt together.

## Upstream notices

The included Uzebox kernel and video core retain their GPL-3.0-or-later
notices. The upstream license text is included in `gpl-3.0.txt`.
