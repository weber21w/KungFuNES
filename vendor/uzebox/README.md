# Uzebox release build dependencies

This directory contains the exact external source files used by the
validated Kung Fu build: five kernel/header files and the packrom utility.
They were copied from the working Uzebox tree on 2026-12-09, with their
existing copyright and GPL notices preserved. See `../../gpl-3.0.txt`.

`tools/build_release.py` builds packrom and lays out an isolated Uzebox
tree under `.build/release-work/`. It builds from the tracked project files
and prebuilt resource data, so no parent checkout, original NES ROM,
emulator or resource-generation packages are needed.

These sources are deliberately kept in the repository rather than fetched
from an unpinned upstream branch. Update and validate them explicitly when
changing the kernel or packrom dependency.
