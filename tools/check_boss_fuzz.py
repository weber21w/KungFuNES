"""Compare randomized boss inputs with the NES, restoring player HP."""

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import random
import shutil
import socket
import subprocess
import time

from build_attract_state import ROOT, run_fceux
from check_native_attract import Debugger, compare, signed_word, world_x
from score_reference import KINDS


def fuzz_inputs(seed, ticks):
    randomizer = random.Random(seed)
    masks = []
    # NES dispatch bits for right/left/down/up and punch/kick.
    # Include opposing directions and both
    # attacks, as well as neutral releases and long held attacks.
    directions = (0, 1, 1, 1, 2, 2, 4, 8, 5, 6, 9, 10, 3, 12)
    attacks = (0, 0, 64, 128, 192)
    while len(masks) < ticks:
        mask = randomizer.choice(directions) | randomizer.choice(attacks)
        masks.extend([mask] * randomizer.randint(1, 36))
    return bytes(masks[:ticks])


def capture(args, out):
    masks = fuzz_inputs(args.seed, args.ticks)
    inputs = out / "inputs.bin"
    inputs.write_bytes(masks)
    ram_path = out / "nes.ram"
    log = run_fceux(out, ROOT / "tools/capture_boss_fuzz.lua",
                   variables={"KUNGFU_FUZZ_RAM": str(ram_path),
                              "KUNGFU_FUZZ_INPUT": str(inputs),
                              "KUNGFU_FUZZ_START": str(args.start),
                              "KUNGFU_FUZZ_FLOOR": str(args.floor),
                              "KUNGFU_FUZZ_SUSTAIN": str(int(args.sustain_boss))},
                   movie=args.movie, timeout=max(90, (args.start + args.ticks) // 60))
    (out / "nes.log").write_text(log)
    data = ram_path.read_bytes()
    if not data or len(data) % 2048:
        raise ValueError("Incomplete NES RAM capture")
    fields = [data[i:i + 2048] for i in range(0, len(data), 2048)]
    if len(fields) <= args.start:
        raise ValueError("NES movie ended before the fuzz window")
    if len(fields) < args.start + args.ticks and fields[-1][0x51] == 2:
        raise ValueError("NES capture ended during the requested fuzz window")
    for index, field in enumerate(fields[args.start:]):
        if field[0x51] == 2 and field[0x6a] != masks[index]:
            raise ValueError(f"NES did not consume the fuzz input at field {args.start + index}")
    segments = []
    begin = None
    for i, ram in enumerate(fields + [bytes(2048)]):
        if begin is None:
            if ram[0x51] == 2 and not ram[0x537]:
                begin = i
        elif ram[0x51] != 2:
            selected = fields[begin:i]
            segments.append((begin, selected, [r[0x6a] for r in selected[1:]]))
            begin = None
    opening = fields[args.start - 1]
    if opening[0x5f] != args.floor or opening[0x8c] != args.kind or not opening[0x85]:
        raise ValueError(f"The movie must have the live {args.boss} boss at --start")
    return segments


def boomerang_state(debugger, nes, port, field):
    if nes[0x5f] != 1:
        return {}, {}
    camera = nes[0x65] * 256 + nes[0x12]
    workspace = debugger.ram(debugger.symbols["floorTwoWorkspace"], 20)
    reference, native = [], []
    for i in range(2):
        phase = nes[0x3f8 + i]
        reference.append((phase, world_x(camera, nes[0x400 + i], nes[0x402 + i]),
                          nes[0x404 + i] - 47) if phase in (2, 3, 4) else None)
        slot = workspace[i * 10:(i + 1) * 10]
        native.append((slot[2], signed_word(slot, 0), slot[5] - 47)
                      if slot[2] in (2, 3, 4) else None)
    return {"boomerangs": reference}, {"boomerangs": native}



def wizard_state(debugger, nes, port, field):
    if nes[0x5f] != 3:
        return {}, {}
    kinds = dict(enumerate(KINDS))
    kinds[17] = 11  # Returning wizard fire has its own native actor kind.
    reference = [nes[0x87 + slot] if nes[0x80 + slot] else None for slot in range(4)]
    native = [kinds.get(port[9 * slot + 6], port[9 * slot + 6])
              if port[9 * slot + 2] else None for slot in range(4)]
    camera = nes[0x65] * 256 + nes[0x12]
    head = (camera + nes[0x398], nes[0x399] - 47) if nes[0x7d] == 2 else None
    port_head = (signed_word(port, 51), port[53]) if port[49] == 2 else None
    return ({"wizard_phase": nes[0x7d], "wizard_actor_kinds": reference, "wizard_head": head,
             "wizard_boss_x": world_x(camera, nes[0x93], nes[0xa4])},
            {"wizard_phase": port[49], "wizard_actor_kinds": native, "wizard_head": port_head,
             "wizard_boss_x": signed_word(port, 36) // 16})


def run(args):
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    segments = capture(args, out)
    symbols = {parts[2]: int(parts[0], 16)
               for line in subprocess.check_output(["avr-nm", str(ROOT / ".build/KungFu.elf")],
                                                    text=True).splitlines()
               if len(parts := line.split()) == 3}
    rom = out / "KungFu.uze"
    shutil.copyfile(ROOT / "default/KungFu.uze", rom)
    trace = []

    def before_tick(debugger, actor, field):
        if field >= args.start:
            commands = [f"WRITE_MEM SRAM {(actor + 16) & 4095} 48"]
            if args.sustain_boss:
                # Boss slot begins 35 bytes before Thomas.
                commands.append(f"WRITE_MEM SRAM {(actor - 28) & 4095} 48")
            debugger.commands(*commands)

    def extra_state(debugger, nes, port, field):
        if field < args.start:
            return {}, {}
        if args.boss == "wizard":
            return wizard_state(debugger, nes, port, field)
        return boomerang_state(debugger, nes, port, field)

    with (out / "emulator.log").open("w") as log:
        with subprocess.Popen(
                [str(args.emulator.resolve()), "--headless", "--paused", "--unthrottled",
                 "--api-port", str(args.port), "--config", str(out / "config.cfg"), str(rom)],
                cwd=out, stdout=log, stderr=subprocess.STDOUT) as emulator:
            try:
                for _ in range(100):
                    try:
                        connection = socket.create_connection(("127.0.0.1", args.port), timeout=2)
                        break
                    except OSError:
                        time.sleep(0.05)
                else:
                    raise RuntimeError("CUzeBox API did not start")
                with connection, connection.makefile("rwb") as stream:
                    connection.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
                    connection.settimeout(30)
                    stream.readline()
                    compare(Debugger(stream, symbols), segments, trace, True, False, True,
                            True, True, True, True, before_tick=before_tick,
                            extra_state=extra_state, debug_from=args.start)
            finally:
                if emulator.poll() is None:
                    emulator.terminate()
                (out / "trace.json").write_text(json.dumps(trace, indent=2) + "\n")
    expected = sum(len(fields) for _, fields, _ in segments)
    mismatch = next((row for row in trace if row["differences"]), None)
    fuzzed = [row for row in trace if row["field"] >= args.start]
    report = {"boss": args.boss, "seed": args.seed, "requested_ticks": args.ticks, "start": args.start,
              "movie": str(args.movie.resolve()),
              "movie_sha256": hashlib.sha256(args.movie.read_bytes()).hexdigest(),
              "input_sha256": hashlib.sha256((out / "inputs.bin").read_bytes()).hexdigest(),
              "restore_player_hp": 48, "restore_boss_hp": 48 if args.sustain_boss else None,
              "firmware_sha256": hashlib.sha256(rom.read_bytes()).hexdigest(),
              "compared_fields": len(trace), "expected_fields": expected,
              "fuzzed_fields": len(fuzzed), "first_divergence": mismatch,
              "player_hit_fields": sum(row["nes"]["health"] < 48 for row in fuzzed),
              "boss_hit_fields": sum(row["nes"]["boss"] is not None and
                                     row["nes"]["boss"][1] < 48 for row in fuzzed),
              "projectile_phase_fields": dict(Counter(
                  str(projectile[0]) for row in fuzzed for projectile in row["nes"].get("boomerangs", [])
                  if projectile is not None))}
    if args.boss == "wizard":
        report["wizard_phase_fields"] = dict(Counter(str(row["nes"]["wizard_phase"]) for row in fuzzed))
        report["wizard_actor_kind_fields"] = dict(Counter(
            str(kind) for row in fuzzed for kind in row["nes"]["wizard_actor_kinds"] if kind is not None))
    (out / "report.json").write_text(json.dumps(report, indent=2) + "\n")
    print(f"Compared {len(trace)}/{expected} fields, including {len(fuzzed)} randomized fields.")
    if mismatch:
        print(f"First divergence at NES field {mismatch['field']}: {mismatch['differences']}")
        for key in mismatch["differences"]:
            print(f"  {key}: NES {mismatch['nes'][key]}, Uzebox {mismatch['uzebox'][key]}")
    return int(mismatch is not None or len(trace) != expected)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--movie", type=Path, required=True,
                        help="FM2 that reaches the selected boss before --start")
    parser.add_argument("--boss", choices=("boomerang", "wizard"), default="boomerang")
    parser.add_argument("--start", type=int,
                        help="first zero-based NES field with randomized inputs (Phil TAS default)")
    parser.add_argument("--ticks", type=int, default=1200)
    parser.add_argument("--seed", type=lambda s: int(s, 0), default=None)
    parser.add_argument("--sustain-boss", action="store_true",
                        help="also restore boss HP before each tick for endurance testing")
    parser.add_argument("--port", type=int, default=19592)
    parser.add_argument("--emulator", type=Path, default=ROOT / "../../tools/CUzeboxEX/cuzebox")
    parser.add_argument("--out", type=Path, default=None)
    args = parser.parse_args()
    args.floor, args.kind, start, seed = {
        "boomerang": (1, 4, 4298, 0x2b03),
        "wizard": (3, 6, 9950, 0x4d03),
    }[args.boss]
    if args.start is None:
        args.start = start
    if args.seed is None:
        args.seed = seed
    if args.out is None:
        args.out = ROOT / f".build/{args.boss}-fuzz"
    if args.start < 1 or args.ticks < 1:
        parser.error("--start and --ticks must be positive")
    return run(args)


if __name__ == "__main__":
    raise SystemExit(main())
