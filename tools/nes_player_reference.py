"""Execute the original ordinary-jump routine for independent trace tests.

This is a deliberately restricted 6502 test interpreter, not an NES emulator.
Unsupported instructions fail rather than approximating behavior.
"""
from extract_nes import ROOT, read_rom
from functools import lru_cache

@lru_cache(maxsize=1)
def reference_rom():
    return read_rom(ROOT/'data/resources/Kung Fu (Japan, USA).nes')

class JumpCPU:
    def __init__(self, prg):
        self.mem=bytearray(65536)
        self.mem[0x8000:]=prg
        self.a=self.x=self.y=0
        self.z=self.n=self.c=False
    def flags(self,value):
        self.z=value==0; self.n=bool(value&128)
        return value
    def run(self,address,stop_at=None):
        pc=address; stack=[]; values=[]
        for _ in range(200):
            if pc==stop_at: return
            op=self.mem[pc]; pc+=1
            if op==0x60:
                if not stack: return
                pc=stack.pop(); continue
            if op in (0x20,0x4c,0x6c):
                target=self.mem[pc]|self.mem[pc+1]<<8
                if op==0x6c:
                    target=self.mem[target]|self.mem[(target&0xff00)|((target+1)&255)]<<8
                if op==0x20: stack.append(pc+2)
                pc=target; continue
            if op==0x48: values.append(self.a); continue
            if op==0x68: self.a=self.flags(values.pop()); continue
            if op==0x18: self.c=False; continue
            if op==0x38: self.c=True; continue
            if op==0x98: self.a=self.flags(self.y); continue
            if op==0x8a: self.a=self.flags(self.x); continue
            if op==0xc8: self.y=self.flags((self.y+1)&255); continue
            if op==0x88: self.y=self.flags((self.y-1)&255); continue
            if op==0xa8: self.y=self.flags(self.a); continue
            if op==0xaa: self.x=self.flags(self.a); continue
            if op==0xe8: self.x=self.flags((self.x+1)&255); continue
            if op==0xca: self.x=self.flags((self.x-1)&255); continue
            if op==0x0a:
                self.c=bool(self.a&128); self.a=self.flags((self.a<<1)&255); continue
            if op==0x2a:
                carry=self.c; self.c=bool(self.a&128)
                self.a=self.flags(((self.a<<1)|int(carry))&255); continue
            if op==0xb1:
                zp=self.mem[pc]; pc+=1
                addr=self.mem[zp]|self.mem[(zp+1)&255]<<8
                self.a=self.flags(self.mem[(addr+self.y)&65535]); continue
            if op==0x4a:
                self.c=bool(self.a&1); self.a=self.flags(self.a>>1); continue
            arg=self.mem[pc]; pc+=1
            if op in (0xd0,0xf0,0x10,0xb0,0x90,0x30):
                take={0xd0:not self.z,0xf0:self.z,0x10:not self.n,0xb0:self.c,0x90:not self.c,0x30:self.n}[op]
                if take: pc+=arg if arg<128 else arg-256
            elif op==0x86: self.mem[arg]=self.x
            elif op==0x95: self.mem[(arg+self.x)&255]=self.a
            elif op==0xb5: self.a=self.flags(self.mem[(arg+self.x)&255])
            elif op==0xb4: self.y=self.flags(self.mem[(arg+self.x)&255])
            elif op in (0xd6,0xf6):
                addr=(arg+self.x)&255
                self.mem[addr]=self.flags((self.mem[addr]+(1 if op==0xf6 else -1))&255)
            elif op==0x15: self.a=self.flags(self.a|self.mem[(arg+self.x)&255])
            elif op==0xd5:
                val=self.mem[(arg+self.x)&255]
                self.c=self.a>=val; self.flags((self.a-val)&255)
            elif op==0xe6: self.mem[arg]=self.flags((self.mem[arg]+1)&255)
            elif op==0x49: self.a=self.flags(self.a^arg)
            elif op in (0x65,0x69,0x75,0x79,0x7d,0x6d,0xed,0xe9,0xfd):
                if op in (0x79,0x7d,0xfd,0x6d,0xed):
                    high=self.mem[pc]; pc+=1
                    offset=self.y if op==0x79 else self.x if op in (0x7d,0xfd) else 0
                    value=self.mem[((arg|high<<8)+offset)&65535]
                elif op==0x65: value=self.mem[arg]
                elif op==0x75: value=self.mem[(arg+self.x)&255]
                else: value=arg
                if op in (0xe9,0xfd,0xed): value^=255
                result=self.a+value+int(self.c)
                self.c=result>255; self.a=self.flags(result&255)
            elif op==0xa6: self.x=self.flags(self.mem[arg])
            elif op==0xa0: self.y=self.flags(arg)
            elif op==0xa2: self.x=self.flags(arg)
            elif op==0xe0:
                self.c=self.x>=arg; self.flags((self.x-arg)&255)
            elif op==0x84: self.mem[arg]=self.y
            elif op==0x05: self.a=self.flags(self.a|self.mem[arg])
            elif op==0x09: self.a=self.flags(self.a|arg)
            elif op==0x45: self.a=self.flags(self.a^self.mem[arg])
            elif op in (0xee,0xce,0xfe,0xde,0x5e):
                high=self.mem[pc]; pc+=1
                addr=((arg|high<<8)+(0 if op in (0xee,0xce) else self.x))&65535
                val=self.mem[addr]
                if op==0x5e:
                    self.c=bool(val&1); val>>=1
                else: val=(val+(1 if op in (0xee,0xfe) else -1))&255
                self.mem[addr]=self.flags(val)
            elif op in (0xad,0xac,0x8d,0x0d,0x2c,0x5d,0x1d,0x9d,0x8c,0x99,0xbd,0xbc,0xbe,0x8e):
                high=self.mem[pc]; pc+=1
                addr=arg|high<<8
                if op in (0x5d,0x1d,0x9d,0xbd): addr=(addr+self.x)&65535
                if op==0x99: addr=(addr+self.y)&65535
                if op==0xbe: addr=(addr+self.y)&65535
                if op==0xbc: addr=(addr+self.x)&65535
                val=self.mem[addr]
                if op==0x8c: self.mem[addr]=self.y
                elif op==0x8e: self.mem[addr]=self.x
                elif op==0xbe: self.x=self.flags(val)
                elif op==0xbc: self.y=self.flags(val)
                elif op==0x99: self.mem[addr]=self.a
                elif op==0xbd: self.a=self.flags(val)
                elif op==0xac: self.y=self.flags(val)
                elif op==0x8d: self.mem[addr]=self.a
                elif op==0xad: self.a=self.flags(val)
                elif op==0x0d or op==0x1d: self.a=self.flags(self.a|val)
                elif op==0x5d: self.a=self.flags(self.a^val)
                elif op==0x9d: self.mem[addr]=self.a
                else: self.z=not(self.a&val); self.n=bool(val&128)
            elif op==0xa5: self.a=self.flags(self.mem[arg])
            elif op==0xa9: self.a=self.flags(arg)
            elif op==0xa4: self.y=self.flags(self.mem[arg])
            elif op==0x85: self.mem[arg]=self.a
            elif op==0xc6: self.mem[arg]=self.flags((self.mem[arg]-1)&255)
            elif op==0x29: self.a=self.flags(self.a&arg)
            elif op==0x25: self.a=self.flags(self.a&self.mem[arg])
            elif op==0xc5:
                self.c=self.a>=self.mem[arg]; self.flags((self.a-self.mem[arg])&255)
            elif op==0xc9:
                self.c=self.a>=arg; self.flags((self.a-arg)&255)
            elif op==0xc0:
                self.c=self.y>=arg; self.flags((self.y-arg)&255)
            elif op==0xb9:
                high=self.mem[pc]; pc+=1
                self.a=self.flags(self.mem[((arg|high<<8)+self.y)&65535])
            else: raise AssertionError(f'Unsupported opcode {op:02x} at {pc-2:04x}')
        raise AssertionError('Jump routine failed to return')

def knife_motion_trace(facing):
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x4a6]=48
    cpu.mem[0x3d4]=128
    cpu.mem[0x3ec]=0x11 if facing else 1
    rows=[]
    for _ in range(32):
        cpu.run(0xc05e)
        rows.append([cpu.mem[0x3d4]-128,cpu.mem[0x3ad]])
    return rows

def knife_contact(posture,step,facing,dx,y):
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x94]=128
    cpu.mem[0x69]=posture*2|facing
    cpu.mem[0x68]=step
    cpu.mem[0xa]=128+dx-4 # Port stores center; original stores left edge.
    cpu.mem[0xb]=y
    cpu.run(0xc094)
    cpu.run(0xc0f3)
    return cpu.a

def knife_throw_trace(low,facing):
    """Execute wind-up/release; stop before the separate cooldown decision."""
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x3e8]=2 if low else 0
    cpu.mem[0xc0]=facing
    cpu.mem[0x8e]=128
    rows=[]
    for tick in range(28):
        if cpu.mem[0x2b]: cpu.mem[0x2b]-=1
        cpu.run(0xbe8a)
        rows.append([cpu.mem[0xb7],cpu.mem[0x2b],int(bool(cpu.mem[0x3ec])),
                     cpu.mem[0x3d4],cpu.mem[0x3d0]])
    return rows

def escape_attempt(elapsed,changes,previous,buttons,same_side=False):
    """Run escape logic until its independent facing-input tail at $A655."""
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x377]=elapsed
    cpu.mem[0x378]=changes
    cpu.mem[0x3ac]=previous
    cpu.mem[0x6a]=buttons
    cpu.mem[0x373]=2 if same_side else 1
    cpu.mem[0x374]=0 if same_side else 1
    cpu.mem[0x375]=1 if same_side else 0
    cpu.mem[0x376]=1
    cpu.mem[0x94]=128
    cpu.mem[0x8e]=132;cpu.mem[0x8f]=124
    cpu.run(0xa5cb,stop_at=0xa655)
    return [cpu.mem[0x373]+cpu.mem[0x374],cpu.mem[0x377],cpu.mem[0x378],cpu.mem[0x3ac]]

def grip_drain_trace(counts):
    """Execute $A76B and its real damage subroutine, normal rate bank."""
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x4a6]=48
    trace=[]
    for count in counts:
        if cpu.mem[0x2a]: cpu.mem[0x2a]-=1
        cpu.mem[0x373]=count
        cpu.run(0xa76b)
        trace.append([cpu.mem[0x4a6],cpu.mem[0x2a],cpu.mem[0x496]])
    return trace

def grab_contact(dx,facing,existing=0,height=0,player_x=128):
    """Execute type-0 post-movement contact and attachment at $AE01."""
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x94]=cpu.mem[0xd4]=player_x
    cpu.mem[0xe5]=1
    cpu.mem[0xb6]=135-height
    cpu.mem[0x9f]=1
    cpu.mem[0x8e]=player_x+dx
    cpu.mem[0xc0]=facing
    cpu.mem[0x373+facing]=existing
    # Existing slot 1; new enemy uses slot 0.
    cpu.mem[0x375+facing]=1
    cpu.run(0xae01)
    offset=cpu.mem[0xce]-player_x
    if offset>127: offset-=256
    if offset < -128: offset+=256
    return [int(cpu.c),offset if cpu.c else 0]

def hit_reaction(posture,step=0,attack=False):
    """Nonlethal damage tail and first animation dispatch, no synthetic code."""
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x69]=posture*2 | (0x10 if attack else 0)
    cpu.mem[0x68]=step
    cpu.mem[0x21]=2
    cpu.mem[0xb6]=108 if posture==2 else 135
    cpu.mem[0x496]=1
    cpu.run(0xc47f)
    cpu.run(0xa826)
    return [135-cpu.mem[0xb6],cpu.mem[0x68],cpu.mem[0x21],
            cpu.mem[0x23],int(bool(cpu.mem[0x69]&0x30))]

def ordinary_jump_trace():
    _,prg,_,info=reference_rom()
    assert info['mapper']==0 and len(prg)==32768
    cpu=JumpCPU(prg)
    cpu.mem[0x69]=4 # airborne, no attack
    cpu.mem[0x68]=10
    cpu.mem[0xb6]=135
    heights=[]
    for _ in range(100):
        if cpu.mem[0x21]: cpu.mem[0x21]-=1
        cpu.run(0xa8a9)
        heights.append(135-cpu.mem[0xb6])
        if not cpu.mem[0x69]&4: return heights
    raise AssertionError('Original jump did not land')

def attack_trace(air=False):
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x69]=0x14 if air else 0x10
    cpu.mem[0x68]=5 if air else 3
    cpu.mem[0xb6]=108 if air else 135
    trace=[]
    for _ in range(80):
        if cpu.mem[0x21]: cpu.mem[0x21]-=1
        cpu.run(0xa8a9 if air else 0xa86d)
        attacking=bool(cpu.mem[0x69]&0x30)
        active=attacking and (air or cpu.mem[0x68]==1)
        trace.append((135-cpu.mem[0xb6],int(attacking),int(active)))
        if (air and not cpu.mem[0x69]&4) or (not air and not attacking): return trace
    raise AssertionError('Attack did not finish')

def chain_trace(buttons):
    """Isolated grounded input+animation routines; NES bit $80=punch, $40=kick."""
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x68]=2; cpu.mem[0xb6]=135
    trace=[]
    for buttons_this_frame in buttons:
        cpu.mem[0x36b] &= buttons_this_frame
        cpu.mem[0x6a]=buttons_this_frame
        if cpu.mem[0x21]: cpu.mem[0x21]-=1
        cpu.run(0xa482)
        cpu.run(0xa86d)
        action=cpu.mem[0x69]&0x30
        trace.append((2 if action==0x10 else 1 if action==0x20 else 0,
                      int(bool(action) and cpu.mem[0x68]==1)))
    return trace

def attack_box(kind,posture,facing,x=128):
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x94]=x
    cpu.mem[0x69]=(0x20 if kind==1 else 0x10)|posture*2|facing
    cpu.run(0xc65b)
    return list(cpu.mem[:4]) # left, top, right, bottom

def enemy_box(kind,low=False):
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    slot=5 if kind==2 else kind
    cpu.x=slot
    cpu.mem[0x0f]=4
    cpu.mem[0x7b]=3 if low else 2
    cpu.mem[0x8e+slot]=128
    cpu.mem[0xb0+slot]=135
    cpu.mem[0x87+slot]=[0,2,3][kind]
    cpu.run(0xc169)
    return list(cpu.mem[4:8])

def hurt_box(posture,step,facing):
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[0x94]=128
    cpu.mem[0x69]=posture*2|facing
    cpu.mem[0x68]=step
    cpu.run(0xc0b6)
    return list(cpu.mem[:4])

def hurt_overlaps(box,hazard,hazard_first=False):
    _,prg,_,_=reference_rom()
    cpu=JumpCPU(prg)
    cpu.mem[:4]=bytes(hazard if hazard_first else box)
    cpu.mem[4:8]=bytes(box if hazard_first else hazard)
    cpu.run(0xc0f3)
    return cpu.a

if __name__=='__main__':
    trace=ordinary_jump_trace()
    print('Original jump heights:',trace)
    print('Updates through landing:',len(trace),'peak:',max(trace))


def player_animation_record(posture,step,attack=0,facing=0):
    """Execute $A900's original nested animation lookup, through $52 publication."""
    cpu=JumpCPU(reference_rom()[1])
    cpu.mem[0x69]=posture*2|facing|({0:0,1:0x20,2:0x10}[attack])
    cpu.mem[0x68]=step
    cpu.run(0xa900)
    return cpu.mem[0x52]


def horizontal_input_direction(buttons):
    """Execute $A4B3's grounded direction dispatch; NES bits 0/1 are R/L."""
    cpu=JumpCPU(reference_rom()[1]);cpu.mem[0x6a]=buttons
    cpu.run(0xa4b3)
    return cpu.mem[0x67]


def vertical_input_posture(buttons,previous_up=0):
    """Execute $A4E6's Up latch and Down dispatch; NES bits 3/2 are U/D."""
    cpu=JumpCPU(reference_rom()[1]);cpu.mem[0x6a]=buttons
    cpu.mem[0x36a]=previous_up
    cpu.run(0xa4e6)
    return (cpu.mem[0x69]&6)//2


def staff_defeat_trace(facing):
    """Execute $AD6F through $ADC7 for staff slot 5, including $C79E."""
    cpu=JumpCPU(reference_rom()[1]);cpu.x=5
    cpu.mem[0x87+5]=3
    cpu.mem[0xb0+5]=135
    cpu.mem[0xce+5]=128
    cpu.mem[0x4a8+5]=facing
    rows=[]
    for _ in range(100):
        cpu.run(0xad6f,stop_at=0xadc7)
        rows.append([cpu.mem[0xce+5]-128,cpu.mem[0xb0+5]-135,
                     cpu.mem[0x486+5],cpu.mem[0xb7+5]])
        if cpu.mem[0xb0+5]>=216:return rows
    raise AssertionError('Staff failed to fall offscreen')


def stair_exit_trace():
    """Run original $8B88, with pre-dispatch timers and sprite X projection."""
    cpu=JumpCPU(reference_rom()[1])
    cpu.mem[0x94]=cpu.mem[0xd4]=128
    cpu.mem[0xb6]=135
    cpu.mem[0x38a]=9;cpu.mem[0x38b]=128;cpu.mem[0x4a6]=48
    cpu.mem[0x60]=3
    rows=[]
    for _ in range(500):
        for timer in (0x21,0x30):
            if cpu.mem[timer]:cpu.mem[timer]-=1
        cpu.mem[0xfc]=0
        cpu.run(0x8b88)
        # $B21F moves world X; sprite projection normally publishes $94.
        cpu.mem[0x94]=cpu.mem[0xd4]
        rows.append([cpu.mem[0x94],135-cpu.mem[0xb6],cpu.mem[0xbd],
                     cpu.mem[0x53b],cpu.mem[0xfc],int(cpu.mem[0x60]!=3)])
        if cpu.mem[0x60]!=3:return rows
    raise AssertionError('Stair sequence failed to finish')


def staff_attack_trace(low,random):
    """Execute $CFF4/$CFDD for one standard normal-difficulty swing."""
    cpu=JumpCPU(reference_rom()[1]);cpu.y=3 if low else 2
    cpu.mem[0x7b]=cpu.y;cpu.mem[0x7c]=1;cpu.mem[0x1a]=random
    cpu.run(0xcff4)
    rows=[[cpu.mem[0xbc],cpu.mem[0x30],cpu.mem[0xfc],0]]
    for _ in range(100):
        if cpu.mem[0x30]:cpu.mem[0x30]-=1
        cpu.mem[0xfc]=0
        cpu.run(0xcfdd,stop_at=0xd039)
        done=int(cpu.mem[0x7c]==0)
        rows.append([cpu.mem[0xbc],cpu.mem[0x30],cpu.mem[0xfc],done])
        if done:return rows
    raise AssertionError('Staff swing failed to finish')


def staff_contact(posture,step,dx,low):
    """Original staff hazard gate/box/collision and normal damage selection."""
    cpu=JumpCPU(reference_rom()[1])
    cpu.mem[0x85]=1;cpu.mem[0x8c]=3;cpu.mem[0xa4]=1
    cpu.mem[0x7b]=3 if low else 2;cpu.mem[0x7a]=1
    cpu.mem[0x93]=128;cpu.mem[0x94]=128+dx
    cpu.mem[0x69]=posture*2;cpu.mem[0x68]=step
    cpu.run(0xc88c,stop_at=0xc462)
    return cpu.mem[0x37a]
