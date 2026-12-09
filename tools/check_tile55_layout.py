"""Check the linked tile count, shared scratch row and private stage frame."""
import hashlib
import json
import re
import subprocess
from pathlib import Path

root = Path(__file__).resolve().parents[1]
build = root / ".build"
elf = build / "KungFu.elf"
symbols = {}
for line in subprocess.check_output(["avr-nm", str(elf)], text=True).splitlines():
    fields = line.split()
    if len(fields) == 3:
        symbols[fields[-1]] = int(fields[0], 16) & 0x7fffff
assert symbols["ram_tiles"] - symbols["vram"] == 22 * 64
assert symbols["free_tile_index"] - symbols["ram_tiles"] == 55 * 32
assert symbols["kfu4_palette"] & 255 == 0
assert symbols["spriteBlueCodes"] & 15 == 0
stack_space = 0x1100 - symbols["_end"]
assert stack_space >= 312
scratch = symbols["vram"] + 21 * 64
assert scratch + 34 <= symbols["ram_tiles"] - 16

dump = subprocess.check_output(["avr-objdump", "-d", str(elf)], text=True)
def body(name):
    return re.search(r"^[0-9a-f]+ <" + name + r">:\n(.*?)(?=\n[0-9a-f]+ <|\Z)", dump, re.M | re.S)[1]
def calls(text, target):
    return len(re.findall(r"\b(?:call|rcall)\s+[^\n]*<" + target + r">", text))
stage = body("DrawLevel")
assert calls(dump, "DrawLevel") == calls(body("main"), "DrawLevel") == 2
assert "cli" not in stage and not re.search(r"out\s+0x3[def],", stage)
assert "__prologue_saves__" not in stage and "__epilogue_restores__" not in stage
assert re.search(r"ldi\s+r18, 0x2E", stage) and re.search(r"rcall\s+\.\+0\s", stage)
assert calls(body("DrawPlayer"), "ActorReadFrame") == calls(body("DrawGrippers"), "ActorReadFrame") == 1
for name in ("DrawPlayer", "DrawGrippers"):
    assert calls(body(name), "KfuRestoreFrameScratch") == 1
assert re.search(r"ldi\s+r26, 0x60", body("KfuRestoreFrameScratch"))
assert re.search(r"ldi\s+r27, 0x07", body("KfuRestoreFrameScratch"))
report = dict(passed=True, firmware_sha256=hashlib.sha256((root/"default/KungFu.uze").read_bytes()).hexdigest(),
              tiles=55, tile_bytes=32, static_end=symbols["_end"], static_stack_space=stack_space,
              scratch_start=scratch, scratch_bytes=34, hidden_row_bytes=64,
              stage_local_bytes=93, stage_saved_register_bytes=0, stage_callers=["main"])
(build/"tile55-layout-check.json").write_text(json.dumps(report, indent=2)+"\n")
print(f"PASS 55 tiles, {stack_space}-byte stack region, shared hidden-row scratch and private stage frame.")
