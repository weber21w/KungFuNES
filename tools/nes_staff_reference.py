"""Execute the staff boss's original 6502 AI using the independent py65 CPU."""
import sys
from pathlib import Path
from nes_player_reference import reference_rom
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT.parent/'SpiRamTiles/build/deps'))
from py65.devices.mpu6502 import MPU

def cpu(prg=None):
    memory=[0]*65536
    memory[0x8000:]=reference_rom()[1] if prg is None else prg
    return MPU(memory=memory)

def call(c,address,stop_at=None):
    c.sp=0xff
    c.stPushWord(0x5fff)
    c.pc=address
    for _ in range(4096):
        if c.pc==0x6000 or c.pc==stop_at:return
        c.step()
    raise AssertionError(f'6502 routine {address:04x} failed to return')

class StaffAI:
    """Normal first-floor AI in original world coordinates.

    Prototype X=24 maps to the ROM's $0070 left retreat bound. Both actors
    share the translation, so distances and fractional cadence stay intact.
    """
    def __init__(self,boss_x,player_x,slow_phase=0):
        self.c=cpu();self.m=self.c.memory
        m=self.m
        m[0x8c]=3;m[0x85]=1;m[0xc5]=1
        m[0x38a]=9;m[0x38b]=192;m[0x20]=slow_phase
        world=boss_x+88;m[0xd3]=world&255;m[0xe4]=world>>8
        self.player(player_x)
    def player(self,x):
        world=x+88;self.m[0xd4]=world&255;self.m[0xe5]=world>>8
    def tick(self,count_random,kind_random,phase_random,hit=None):
        m=self.m
        # Execute the actual pre-dispatch global timer loop, including
        # $44's slow clock rather than approximating it as field-rate.
        call(self.c,0x8321,stop_at=0x8338)
        m[0x18]=count_random;m[0x19]=kind_random;m[0x1a]=phase_random;m[0xfc]=0
        if hit is not None:m[0x495]=int(hit)
        call(self.c,0xb9d8)
        self.c.x=5 # $ACDF actor dispatch selects staff slot before $CFA0.
        call(self.c,0xcfa0)
        kind,phase=m[0x7b],m[0x7a]
        state=1 if kind==0 else 8 if kind==1 else (9 if phase==3 else 4 if phase==2 else 7 if phase==1 else 5)
        frame=(10,11,12,13,21,23,14,15,22,24)[m[0xbc]]
        return [(m[0xe4]<<8|m[0xd3])-88,state,frame,m[0x30],m[0x49d],m[0x7c],m[0x44],m[0xfc],m[0x20]]


def staff_hit_trace(posture,attack,timers):
    """Execute original AI followed by $C208 for a sustained attack window.

    A 100-HP fixture keeps repeated jump kicks nonlethal so the trace covers
    counter reactions and the original active-attack latch rather than death.
    The parent's alternate-field collision schedule is outside this fixture.
    """
    ref=StaffAI(128,148)
    m=ref.m;m[0xa4]=1;m[0xb5]=135;m[0x4a5]=100
    rows=[]
    for timer in timers:
        ref.tick(0,0,0,hit=None)
        boss_x=(m[0xe4]<<8|m[0xd3])-88
        m[0x93]=boss_x;m[0x94]=148
        m[0x69]=(2 if posture==1 else 4 if posture==2 else 0)|((32 if attack==1 else 16) if timer else 0)
        m[0x68]=4 if posture==2 else 2 if timer>19 else 1 if timer>12 else 0
        call(ref.c,0xc208)
        rows.append([m[0x4a5],boss_x,int(bool(m[0x4b6])),int(bool(m[0x495]))])
    return rows


def stair_pan_offsets(mirror=False):
    """Execute $8B4D: the offscreen stair map pans 112 pixels in 56 fields."""
    c=cpu();m=c.memory;m[0x372]=int(mirror);m[0x60]=2
    m[0x64]=144 if mirror else 112
    offsets=[]
    while m[0x60]==2:
        call(c,0x8b4d)
        offsets.append((-m[0x64])&255 if mirror else m[0x64])
        assert len(offsets)<=56
    assert m[0x60]==3 and len(offsets)==56
    return offsets


def native_blocks_move(kind,distance,direction):
    """Run $B9D8/$BA0D and the $A696 walking gate before fraction advance."""
    c=cpu();m=c.memory
    m[0x8c]=kind;m[0x67]=1 if direction>0 else 2
    player=512;enemy=player+distance
    m[0xd4]=player&255;m[0xe5]=player>>8
    m[0xd3]=enemy&255;m[0xe4]=enemy>>8
    call(c,0xb9d8);call(c,0xba0d)
    c.pc=0xa696
    for _ in range(256):
        if c.pc in (0xa6d1,0xa76b):return c.pc==0xa76b
        c.step()
    raise AssertionError('Native walking gate failed to finish')
