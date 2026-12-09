"""Capture NES work RAM for replay verification."""
import os
import shlex
import shutil
import signal
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

from nes_player_reference import reference_rom

ROOT = Path(__file__).resolve().parents[1]


def run_fceux(work, script, *, variables, timeout, movie=None):
    executable = os.environ.get("FCEUX") or "fceux"
    fceux = shutil.which(executable)
    if not fceux:
        raise RuntimeError("Install FCEUX with Lua support or set FCEUX to its executable")

    (work / "game.nes").write_bytes(reference_rom()[0])
    command = [str(Path(fceux).absolute()), "--sound", "0", "--pal", "0",
               "--newppu", "0", "--gamegenie", "0", "--loadlua", str(script)]
    if movie is not None:
        movie_copy = work / "input.fm2"
        shutil.copyfile(movie, movie_copy)
        command.extend(("--playmov", str(movie_copy)))
    command.append("game.nes")
    env = dict(os.environ, FCEUX_HOME=str(work), QT_QPA_PLATFORM="offscreen",
               SDL_AUDIODRIVER="dummy", **variables)

    def run():
        return subprocess.run(command, cwd=work, env=env, capture_output=True,
                              timeout=timeout)

    result = run()
    if (sys.platform == "linux" and result.returncode == -signal.SIGABRT
            and b"buffer overflow detected" in result.stderr):
        library = work / "realpath.so"
        source = ROOT / "tools/fceux_realpath_compat.c"
        compiler = shlex.split(os.environ.get("HOSTCC", "cc"))
        subprocess.run([*compiler, "-shared", "-fPIC", "-o", str(library), str(source)],
                       check=True)
        env["LD_PRELOAD"] = " ".join(filter(None, (str(library), env.get("LD_PRELOAD"))))
        result = run()
    log = (result.stdout + result.stderr).decode(errors="replace")
    if result.returncode:
        raise RuntimeError(f"FCEUX capture failed ({result.returncode})\n{log}")
    return log


def capture_ram(movie=None, field_count=1972):
    with TemporaryDirectory(prefix="kungfu-attract-") as directory:
        work = Path(directory)
        capture = work / "ram.bin"
        log = run_fceux(work, ROOT / "tools/capture_attract.lua", movie=movie,
                        timeout=max(60, field_count // 60), variables={
                            "KUNGFU_ATTRACT_CAPTURE": str(capture),
                            "KUNGFU_CAPTURE_FIELDS": str(field_count),
                        })
        if not capture.is_file():
            raise RuntimeError(f"FCEUX attract capture did not write RAM\n{log}")
        data = capture.read_bytes()
        if len(data) != field_count * 2048:
            raise ValueError(f"Incomplete NES RAM capture for {field_count} fields")
        return data


def demo_fields(ram):
    ram_size = 2048
    if len(ram) % ram_size:
        raise ValueError("Incomplete NES RAM field")
    first = None
    fields = []
    for index, offset in enumerate(range(0, len(ram), ram_size)):
        field = ram[offset:offset + ram_size]
        # $6c marks demo control. $51 stays at 2 through the death
        # animation, then clears as the demo returns to the title.
        if first is None:
            if field[0x6c] != 1 or field[0x51] != 2:
                continue
            first = index
        if field[0x51] != 2:
            return first, fields
        fields.append(field)
    raise ValueError("FCEUX capture did not contain a complete NES attract demo")
