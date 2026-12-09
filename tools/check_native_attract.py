"""Compare the NES attract demo or FM2 gameplay with native Uzebox gameplay."""

import argparse
import json
import shutil
import socket
import subprocess
import time
from pathlib import Path

from build_attract_state import ROOT, capture_ram, demo_fields
from build_attract_inputs import demo_runs, uzebox_pad


def demo_inputs():
    for mask, duration in demo_runs():
        yield from (mask for _ in range(duration))


class Debugger:
    def __init__(self, stream, symbols):
        self.stream = stream
        self.symbols = symbols

    def command(self, command):
        return self.commands(command)[0]

    def commands(self, *commands):
        self.stream.write(("\n".join(commands) + "\n").encode())
        self.stream.flush()
        return [self.reply(command) for command in commands]

    def reply(self, command):
        while line := self.stream.readline():
            reply = json.loads(line)
            if "event" in reply:
                continue
            if not reply.get("ok"):
                raise RuntimeError(f"{command}: {reply}")
            return reply
        raise RuntimeError(f"CUzeBox disconnected during {command}")

    def run_to(self, name, *setup):
        pc = self.symbols[name] // 2
        self.commands(*setup, f"RUN_TO {pc}")
        until = time.monotonic() + 20
        while time.monotonic() < until:
            status = self.command("RUN_STATUS")
            if status["paused"] and status["break_hit"]:
                if status["break_addr"] != pc:
                    raise RuntimeError(f"CUzeBox stopped at {status['break_addr']:#x} before {name}")
                if status["run_target_active"]:
                    self.command("BREAK TEMP CLEAR")
                return
            time.sleep(0.001)
        raise RuntimeError(f"CUzeBox did not reach {name}")

    def frames(self, count):
        target = self.command("GET_FRAME")["frame"] + count
        self.command(f"RUN_FRAMES {count}")
        self.command(f"WAIT_FRAME {target}")

    def ram(self, address, size):
        return bytes(self.command(f"READ_MEM SRAM {address & 4095} {size}")["values"])

    def spi(self, address, size):
        return bytes(self.command(f"READ_MEM SPIRAM {address} {size}")["values"])


def signed_word(data, offset):
    return int.from_bytes(data[offset:offset + 2], "little", signed=True)


def world_x(camera, screen_x, screen_page):
    # The NES stores the screen-relative page modulo 256.
    relative_page = (screen_page - 1 + 128) % 256 - 128
    return camera + screen_x + relative_page * 256


def detailed_state(nes, port, knives):
    camera = nes[0x65] * 256 + nes[0x12]
    nes_x = [world_x(camera, nes[0x8e + i], nes[0x9f + i])
             if nes[0x80 + i] else None for i in range(4)]
    port_x = [
        signed_word(port, 9 * i) // 16 if port[9 * i + 2] else None
        for i in range(4)
    ]
    nes_knives = [
        (camera + nes[0x3d4 + i] + 4, nes[0x3d0 + i] - 47)
        if nes[0x3ec + i] else None for i in range(4)
    ]
    if port[64] in (4, 6):
        # UpdateKnives skips these corridor modes. Floor two uses the
        # projectile storage as working memory for falling hazards.
        port_knives = [None] * 4
    else:
        port_knives = [
            (signed_word(knife, 0), knife[2]) if knife[3] else None
            for knife in knives
        ]
    # Death cancels attack and grip effects. The NES may leave those
    # flags latched while the death animation is playing.
    nes_alive = nes[0x4a6] < 128
    nes_grips = nes[0x373] + nes[0x374] if nes_alive else 0
    nes_attack = 2 if nes[0x69] & 16 else int(bool(nes[0x69] & 32))
    return (
        {"height": 135 - nes[0xb6], "crouching": (nes[0x69] >> 1) & 1,
         "attack": nes_attack if nes_alive else 0,
         "grips": nes_grips, "enemy_x": nes_x, "knives": nes_knives},
        {"height": signed_word(port, 73) // 16, "crouching": port[79],
         "attack": port[84], "grips": port[90], "enemy_x": port_x, "knives": port_knives},
    )


def visible_boss(nes, port):
    # The NES keeps its dormant boss offscreen from round start.
    # Compare each boss once its center enters the camera.
    floor = nes[0x5f]
    camera = nes[0x65] * 256 + nes[0x12]
    ref_x = world_x(camera, nes[0x93], nes[0xa4])
    uzebox_x = signed_word(port, 36) // 16
    ref_kind = (3, 4, 5, 6, 7)[floor]
    uzebox_kind = (2, 4, 11, 12, 16)[floor]
    reference = (ref_x, nes[0x4a5] if nes[0x4a5] < 128 else 0)
    native = (uzebox_x, port[43])
    if not (nes[0x85] and nes[0x8c] == ref_kind and camera <= ref_x < camera + 256):
        reference = None
    if not (port[38] and port[42] == uzebox_kind and camera <= uzebox_x < camera + 256):
        native = None
    return reference, native


def decimal_value(digits):
    value = 0
    for digit in digits:
        value = value * 10 + digit
    return value


def compare(debugger, segments, trace, spawn_debug, seed_nes_rng, stop_early,
            state_details, boss_details, score_details, session_details, native_demo=False,
            before_tick=None, extra_state=None, debug_from=None):
    first, fields, masks = segments[0]
    debugger.frames(180)
    ready = debugger.symbols["ready"]
    for _ in range(100):
        if debugger.ram(ready, 1) == b"\x01":
            break
        debugger.frames(20)
    else:
        raise RuntimeError("The Uzebox release did not finish loading its asset bank")

    # $53 is the title difficulty. $8553 independently sets the
    # spawn-delay flag $6b in the unattended demo.
    game_b = fields[0][0x53]
    start_buttons = 8 | (32 if game_b else 0)
    if not native_demo:
        debugger.command(f"SET_INPUT 0 {start_buttons} 1")
    debugger.run_to("PreparePlayerGameplay")
    if debugger.ram(debugger.symbols["gameB"], 1) != bytes((game_b,)):
        raise RuntimeError("Uzebox did not start on the NES demo difficulty")
    if not native_demo and fields[0][0x6b] and not game_b:
        flags = debugger.symbols["turnFlags"]
        value = debugger.ram(flags, 1)[0] | 4
        debugger.command(f"WRITE_MEM SRAM {flags & 4095} {value}")
    regs = debugger.command("READ_REGS")["regs"]
    actor = regs[24] | regs[25] << 8
    manifest = json.loads((ROOT / ".build/voice-bank/manifest.json").read_text())
    sections = {section["name"]: section for section in manifest["actor_sections"]}

    def sample(field, nes, port, mask):
        debug = spawn_debug and (debug_from is None or field >= debug_from)
        # X is integer on NES and in sixteenths of a pixel on Uzebox.
        # NES sets X's high byte to $7f to hide a fallen Thomas. The
        # port retains X and leaves him below the bottom of the scene.
        nes_hidden = nes[0x4a6] >= 128 and nes[0xe5] == 0x7f
        native_hidden = port[87] == 0 and signed_word(port, 73) < -1295
        reference = {
            "x": None if nes_hidden else nes[0xe5] * 256 + nes[0xd4],
            "facing_right": None if nes_hidden else nes[0x69] & 1,
            "health": nes[0x4a6] if nes[0x4a6] < 128 else 0,
            "enemies": sum(bool(value) for value in nes[0x80:0x84]),
        }
        native = {
            "x": None if native_hidden else int.from_bytes(port[71:73], "little") // 16,
            "facing_right": None if native_hidden else port[78] & 1,
            "health": port[87] & 127,
            "enemies": sum(bool(port[2 + slot * 9]) for slot in range(4)),
        }
        if debug or state_details:
            if nes[0x5f] >= 3:
                # KnifeIO uses SPI RAM on floors four and five.
                knife_state = sections["knife_state"]
                slots = debugger.spi(knife_state["offset"], knife_state["bytes"])
                knives = [slots[i:i + 6] for i in range(0, 24, 6)]
            else:
                extra = debugger.ram(debugger.symbols["extraKnives"], 12)
                knives = [port[45:51], port[51:57], extra[:6], extra[6:]]
        if state_details:
            nes_details, port_details = detailed_state(nes, port, knives)
            reference.update(nes_details)
            native.update(port_details)
        if boss_details:
            reference["boss"], native["boss"] = visible_boss(nes, port)
        if score_details:
            reference["score"] = decimal_value(nes[0x530:0x537])
            native["score"] = decimal_value(debugger.spi(sections["score_state"]["offset"], 7))
        if session_details:
            session = debugger.ram(debugger.symbols["session"], 4)
            reference.update(timer=decimal_value(nes[0x390:0x394]),
                             lives=nes[0x5c], dragons=nes[0x56])
            native.update(timer=int.from_bytes(session[:2], "little"),
                          lives=session[3],
                          dragons=debugger.ram(debugger.symbols["dragonCount"], 1)[0])
        if extra_state:
            nes_extra, port_extra = extra_state(debugger, nes, port, field)
            reference.update(nes_extra)
            native.update(port_extra)
        changes = [key for key in reference if reference[key] != native[key]]
        row = dict(field=field, nes_input=mask, nes=reference, uzebox=native,
                   differences=changes)
        if debug:
            groups = debugger.ram(debugger.symbols["retiredGroups"], 24)
            rng = debugger.ram(debugger.symbols["nativeRandom"] + 3, 5)
            group = groups[:12] if groups[11] == 255 else groups[12:]
            row["spawn"] = {
                "nes": {"rng": nes[0x1b], "phase": nes[0x49],
                        "slow_clock": nes[0x20], "delay": nes[0x33],
                        "class": nes[0x76], "remaining": nes[0x75]},
                "uzebox": {"rng": rng[0], "phase": rng[4],
                           "slow_clock": rng[1] & 15,
                           "delay": group[3], "class": group[2], "remaining": group[0]},
            }
            row["actor_bytes"] = list(port[71:])
            row["enemy_bytes"] = [list(port[i:i + 9]) for i in range(0, 36, 9)]
            row["knife_bytes"] = [list(knife) for knife in knives]
            row["boss_bytes"] = list(port[36:45])
            row["combat_bytes"] = list(port[45:71])
            row["prior_strike"] = debugger.ram(debugger.symbols["priorStrike"], 1)[0]
            row["hit_count"] = debugger.ram(debugger.symbols["throwerHit"], 1)[0]
            row["nes_boss"] = {
                "state": nes[0x85], "kind": nes[0x8c],
                "health": nes[0x4a5], "x": nes[0x93],
                "page": nes[0xa4], "facing": nes[0xab],
                "sprite": nes[0xb3],
            }
            row["nes_action"] = [nes[i] for i in (0x68, 0x69, 0x21, 0x23)]
        trace.append(row)

    def replay(first, fields, masks, actor):
        sample(first, fields[0], debugger.ram(actor - 71, 91), None)
        if stop_early and trace[-1]["differences"]:
            return False
        for tick, (nes, mask) in enumerate(zip(fields[1:], masks, strict=True), 1):
            # DrawLevel has already loaded its prior-field controller mask
            # into r12:r13. Replace only that input before the ordinary tick.
            pad = uzebox_pad(mask)
            if before_tick:
                before_tick(debugger, actor, first + tick)
            if native_demo:
                regs = debugger.command("READ_REGS")["regs"]
                if (regs[12] | regs[13] << 8) != pad:
                    raise RuntimeError(f"Native attract pad differs at NES field {first + tick}")
                debugger.run_to("KfuGameplayStateReady")
            else:
                debugger.run_to("KfuGameplayStateReady",
                                f"WRITE_REG R12 {pad & 255}", f"WRITE_REG R13 {pad >> 8}")
            sample(first + tick, nes, debugger.ram(actor - 71, 91), mask)
            if stop_early and trace[-1]["differences"]:
                return False
            if tick != len(masks):
                debugger.run_to("PreparePlayerGameplay")
        return True

    if seed_nes_rng and masks:
        # The field clock has already advanced the PRNG at this breakpoint.
        # Copy only the NES LFSR bytes represented in the port's state.
        rng = debugger.symbols["nativeRandom"] & 4095
        seed = fields[1][0x18:0x1d]
        words = " ".join(map(str, seed[:4]))
        debugger.command(f"WRITE_MEM SRAM {rng} {words}")
        debugger.command(f"WRITE_MEM SRAM {rng + 6} {seed[4]}")
        # AVR strike processing applies the preceding NES field's
        # collision result. Its even strike phase follows NES $49 even.
        phase = (fields[1][0x49] + 1) & 255
        debugger.command(f"WRITE_MEM SRAM {rng + 7} {phase}")
    for index, (first, fields, masks) in enumerate(segments):
        if index:
            # Advance the actual Uzebox scene transition without restoring
            # player state. A different floor is a trajectory divergence.
            expected = fields[0][0x5f]
            previous = segments[index - 1][1][-1]
            if expected != previous[0x5f]:
                debugger.run_to("KfuEntranceBegin")
            elif previous[0x4a6] >= 128:
                debugger.run_to("KfuRetryEntranceBegin")
            debugger.run_to("PreparePlayerGameplay")
            floor = debugger.ram(debugger.symbols["playerFloor"], 1)[0]
            if floor != expected:
                trace.append(dict(field=first, nes_input=None, nes={"floor": expected},
                                  uzebox={"floor": floor}, differences=["floor"]))
                return
            regs = debugger.command("READ_REGS")["regs"]
            actor = regs[24] | regs[25] << 8
        begin = len(trace)
        if not replay(first, fields, masks, actor):
            return
        matching = sum(not row["differences"] for row in trace[begin:])
        print(f"Floor {fields[0][0x5f] + 1}, NES fields {first}–{first + len(fields) - 1}: "
              f"{matching} of {len(fields)} matching gameplay states.", flush=True)



def movie_segments(path, tick_limit, reference_ram=None):
    # Let FCEUX execute the FM2 including reset commands, title input,
    # and controller latching. $6a is the mask consumed by the game.
    with path.open("rb") as recording:
        movie_fields = sum(line.startswith(b"|") for line in recording)
    if not movie_fields:
        raise ValueError(f"{path} has no text FM2 inputs")
    capture_fields = min(movie_fields, tick_limit + 2000) if tick_limit else movie_fields
    if reference_ram is None:
        ram = capture_ram(path, capture_fields)
    else:
        ram = reference_ram.read_bytes()
        if len(ram) != movie_fields * 2048:
            raise ValueError(f"{reference_ram} does not contain one NES RAM dump per FM2 field")
        ram = ram[:capture_fields * 2048]
    fields = [ram[offset:offset + 2048] for offset in range(0, len(ram), 2048)]
    segments = []
    first = None
    remaining = tick_limit
    for i, field in enumerate(fields + [bytes(2048)]):
        if first is None:
            if field[0x51] == 2 and not field[0x537]:
                first = i
            continue
        if field[0x51] == 2:
            continue
        count = i - first - 1
        if remaining is not None:
            count = min(remaining, count)
            remaining -= count
        segment = fields[first:first + count + 1]
        segments.append((first, segment, [field[0x6a] for field in segment[1:]]))
        if remaining == 0:
            break
        first = None
    if not segments:
        raise ValueError("FM2 capture never reached gameplay")
    return segments


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--emulator", default=ROOT / "../../tools/CUzeboxEX/cuzebox")
    parser.add_argument("--movie", type=Path,
                        help="compare successive gameplay intervals of a text FM2")
    parser.add_argument("--reference-ram", type=Path,
                        help="reuse a full FCEUX RAM capture of the same FM2")
    parser.add_argument("--stop-at-divergence", action="store_true")
    parser.add_argument("--state-details", action=argparse.BooleanOptionalAction, default=True,
                        help="compare posture, attacks, grabs, enemy X and knives (default)")
    parser.add_argument("--boss-details", action="store_true",
                        help="also compare the position and health of visible bosses")
    parser.add_argument("--score-details", action="store_true",
                        help="also compare the running score")
    parser.add_argument("--session-details", action="store_true",
                        help="also compare the stage timer, lives and dragon count")
    parser.add_argument("--port", type=int, default=19484)
    parser.add_argument("--fields", type=int, help="limit the number of gameplay ticks")
    parser.add_argument("--spawn-debug", action="store_true",
                        help="also record the spawn timer, group class and RNG byte")
    parser.add_argument("--seed-nes-rng", action=argparse.BooleanOptionalAction,
                        help="inject NES RNG and pad state for diagnostics")
    parser.add_argument("--out", type=Path, default=ROOT / ".build/native-attract")
    args = parser.parse_args()
    native_demo = args.movie is None and args.seed_nes_rng is not True
    seed_nes_rng = bool(args.seed_nes_rng)
    if args.fields is not None and args.fields < 1:
        parser.error("--fields must be positive")
    if args.reference_ram and args.movie is None:
        parser.error("--reference-ram requires --movie")
    if args.movie:
        segments = movie_segments(args.movie, args.fields, args.reference_ram)
    else:
        first, fields = demo_fields(capture_ram())
        # The demo controller disengages when Thomas dies. Feed neutral input
        # through the rest of the reference's death animation.
        masks = list(demo_inputs())
        active_ticks = next(i for i, ram in enumerate(fields[1:]) if not ram[0x6c])
        if [ram[0x6a] for ram in fields[1:active_ticks + 1]] != masks[:active_ticks]:
            raise RuntimeError("The extracted controller stream disagrees with NES RAM")
        masks = masks[:active_ticks] + [0] * (len(fields) - 1 - active_ticks)
        if args.fields is not None:
            masks = masks[:args.fields]
            fields = fields[:len(masks) + 1]
        segments = [(first, fields, masks)]

    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    rom = out / "KungFu.uze"
    shutil.copyfile(ROOT / "default/KungFu.uze", rom)
    elf = ROOT / ".build/KungFu.elf"
    symbols = {parts[2]: int(parts[0], 16)
               for line in subprocess.check_output(["avr-nm", str(elf)], text=True).splitlines()
               if len(parts := line.split()) == 3}
    trace = []
    report = out / "trace.json"
    with (out / "emulator.log").open("w") as log:
        with subprocess.Popen(
            [str(ROOT.joinpath(args.emulator).resolve()), "--headless", "--paused",
             "--unthrottled", "--api-port", str(args.port), "--config",
             str(out / "config.cfg"), str(rom)],
            cwd=out, stdout=log, stderr=subprocess.STDOUT,
        ) as emulator:
            try:
                for _ in range(100):
                    try:
                        connection = socket.create_connection(("127.0.0.1", args.port), timeout=2)
                        break
                    except OSError:
                        time.sleep(0.05)
                else:
                    raise RuntimeError(f"CUzeBox API unavailable. See {out / 'emulator.log'}")
                with connection, connection.makefile("rwb") as stream:
                    connection.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
                    connection.settimeout(30)
                    stream.readline()
                    debugger = Debugger(stream, symbols)
                    compare(debugger, segments, trace,
                            args.spawn_debug, seed_nes_rng, args.stop_at_divergence,
                            args.state_details, args.boss_details, args.score_details,
                            args.session_details, native_demo)
                    if native_demo and args.fields is None and len(trace) == len(segments[0][1]):
                        next_tick = symbols["PreparePlayerGameplay"] // 2
                        debugger.command(f"BREAK SET {next_tick}")
                        debugger.run_to("Title")
                        debugger.command(f"BREAK CLEAR {next_tick}")
                        print("Native attract returned to the title.")
                        debugger.run_to("PreparePlayerGameplay")
                        debugger.run_to("KfuGameplayStateReady", "SET_INPUT 0 8 4")
                        debugger.run_to("PreparePlayerGameplay")
                        if debugger.ram(symbols["turnFlags"], 1)[0] & 4:
                            raise RuntimeError("Start did not leave native attract mode")
                        print("Start interrupted the next demo and began a new game.")
            finally:
                if emulator.poll() is None:
                    emulator.terminate()
                report.write_text(json.dumps(trace, indent=2) + "\n")

    divergence = next((row for row in trace if row["differences"]), None)
    if divergence:
        for key in divergence["nes"]:
            mismatch = next((row for row in trace if key in row["differences"]), None)
            if mismatch:
                print(f"{key} first differs at NES field {mismatch['field']} "
                      f"(input ${mismatch['nes_input'] or 0:02x}). "
                      f"NES {mismatch['nes'][key]}, Uzebox {mismatch['uzebox'][key]}.")
    expected = sum(len(segment) for _, segment, _ in segments)
    print(f"Compared {len(trace)} of {expected} captured NES/Uzebox states. Trace: {report}")
    return int(divergence is not None or len(trace) != expected)


if __name__ == "__main__":
    raise SystemExit(main())
