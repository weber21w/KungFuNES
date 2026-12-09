"""Build the single release UZE from tracked files and bundled Uzebox sources."""
from pathlib import Path
import hashlib
import os
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]


def run(*args, cwd):
    subprocess.run(args, cwd=cwd, check=True,
                   env=dict(os.environ, PYTHONDONTWRITEBYTECODE="1"))


def main():
    # Fixed scratch directory: never clean the developer's main .build tree.
    work = ROOT / ".build/release-work"
    if work.exists():
        shutil.rmtree(work)
    tree = work / "uzebox"
    project = tree / "demos/KungFu"
    project.mkdir(parents=True)

    # A Git file list excludes the local NES ROM, caches and diagnostic files.
    files = subprocess.check_output(["git", "ls-files", "-z"], cwd=ROOT)
    for raw in files.split(b"\0"):
        if not raw:
            continue
        path = Path(os.fsdecode(raw))
        if path.suffix.lower() == ".nes" or path.parts[0] == ".build":
            raise ValueError(f"Unexpected release input: {path}")
        target = project / path
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / path, target)

    shutil.copytree(ROOT / "vendor/uzebox/kernel", tree / "kernel")
    (tree / "bin").mkdir()
    run("g++", "-O2", str(ROOT / "vendor/uzebox/tools/packrom/packrom.cpp"),
        "-o", str(tree / "bin/packrom"), cwd=ROOT)

    # Force assembly and packaging even if a prebuilt UZE was committed.
    (project / "default/KungFu.uze").unlink(missing_ok=True)
    run("make", "-j2", "PYTHON=python3 -S", cwd=project)
    for check in ("check_tile55_layout.py", "check_voice_runtime.py",
                  "check_foreground_spi_window.py"):
        run("python3", "-S", f"tools/{check}", cwd=project)

    output = ROOT / "default/KungFu.uze"
    output.parent.mkdir(exist_ok=True)
    shutil.copyfile(project / "default/KungFu.uze", output)
    print(f"Release UZE: {output}", flush=True)
    print(f"SHA-256: {hashlib.sha256(output.read_bytes()).hexdigest()}", flush=True)


if __name__ == "__main__":
    main()
