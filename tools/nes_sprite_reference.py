"""Kung Fu sprite records decoded from the local verified NES ROM.
$B2F8 selects attributes via $A130; type 2 (knife thrower) and type 9
(Thomas falling) both use palette 0. $8EC6 decodes column runs.
$C034 emits knife CHR tile $0A; $8FB1 selects sprite pattern table zero.
Thomas walking/stair records reuse background CHR; his defeated record uses
sprite CHR. Walking pixels are checked against the original PPU write streams.
"""
from PIL import Image
from extract_nes import read_rom, decode_tile, ROOT
import hashlib
rom,prg,chr_data,_=read_rom(ROOT/'data/resources/Kung Fu (Japan, USA).nes')
assert hashlib.sha256(rom).hexdigest()=='ba57badd19db565481c5d9d7f86bfa0a919725a9661144d69925f501c9a0f4a1'
def byte(address):return prg[address-0x8000]
def word(address):return byte(address)|(byte(address+1)<<8)
# Palette slots are exact NES indices; RGB332 uses the existing Thomas colors.
assert byte(0xa132)&3==byte(0xa139)&3==0
assert prg[0x5bef:0x5bf3]==bytes([0x22,0x27,0x30,0x01])
PALETTE=(0x28,0x67,0xf6,0x00)
def tile(index,palette=PALETTE):
    return bytes(palette[v] for v in decode_tile(chr_data[index*16:index*16+16]))
def pose(actor_type,state,floor=0):
    if actor_type==0 and state<9:
        offset=byte(0x9fd0+state)
        count=5 if offset in (0x4b,0x5f) else 10
        out=Image.new('P',(40,48),0x28)
        for i in range(count):
            out.paste(Image.frombytes('P',(8,8),tile(byte(0x9fd9+offset+i),actor_palette(0))),((i//5)*8,8+(i%5)*8))
        return out,8
    pointer=word(word(0x9bd2+2*actor_type)+2*state)
    width,columns,first=byte(pointer),byte(pointer+1),byte(pointer+2)
    assert 1<=width<=6 and 1<=columns<=5
    # Mr.X live records use the $1000 sprite bank ($63 bit3); death22
    # returns to $0000. Walking/stair records reuse background patterns too.
    # His defeated state4 uses the actual sprite patterns ($0000).
    pattern_base=256 if actor_type==7 and state<22 or actor_type==9 and state<4 else 0
    out=Image.new('P',(40,48),0x28);p=pointer+3
    for column in range(columns):
        count,y=byte(p),byte(p+1);p+=2
        assert y+count*8<=48
        for row in range(count):
            out.paste(Image.frombytes('P',(8,8),tile(pattern_base+byte(p),actor_palette(actor_type,floor))),(column*8,y+row*8));p+=1
    if actor_type==9 and pattern_base:
        # These background-pattern foot tiles contain floor pixels. Mask the
        # same $2A underlay as background_actor before moving them up stairs.
        floor=tile(256+0x2a)
        for y in range(40,48):
            for x in range(40):
                base=floor[(y&7)*8+(x&7)]
                if base!=0x28 and out.getpixel((x,y))==base:out.putpixel((x,y),0x28)
    # $B309 subtracts $A14F[type] before rendering the six-column record.
    return out,byte(0xa14f+actor_type)-first*8
DEATH_DELTAS=tuple(v if v<128 else v-256 for v in prg[0x3caa:0x3cc2])


def background_actor(index):
    """Decode $DB3E PPU writes used to draw Thomas in the NES background."""
    address=byte(0x8056+index)|(byte(0x80a5+index)<<8)
    out=Image.new('P',(256,240),0x28)
    assert address>=0x8000
    for _ in range(100):
        high=byte(address)
        if not high:
            # NES Thomas is background artwork. His bottom tile row contains
            # floor pixels; remove pixels identical to the underlying $2A
            # floor tile before turning that row into a transparent sprite.
            floor=tile(256+0x2a)
            for y in range(176,184):
                for x in range(256):
                    base=floor[(y&7)*8+(x&7)]
                    if base!=0x28 and out.getpixel((x,y))==base:out.putpixel((x,y),0x28)
            return out
        target=(high<<8)|byte(address+1);command=byte(address+2);address+=3
        count=command&63 or 64
        for j in range(count):
            pattern=byte(address+(0 if command&64 else j))
            location=target+j*(32 if command&128 else 1)
            if 0x2000<=location<0x23c0 and pattern!=0x2a:
                pixels=tile(256+pattern)
                out.paste(Image.frombytes('P',(8,8),pixels),((location%32)*8,((location-0x2000)//32)*8))
        address+=1 if command&64 else count
    raise ValueError('Unterminated PPU stream')


# Quantize the stage palette to the Uzebox DAC; preserve Thomas's established
# skin/white/dark mapping. Floor-one palette 3 is patched from $DB48 by $853F.
NES_TO_UZE={0x0f:0x00,0x17:0x1d,0x27:0x67,0x30:0xf6,0x01:0x00,0x31:0xe3,0x14:0x83,0x3b:0xf0,0x08:0x0a,0x28:0x37,0x19:0x20,0x25:0x5f,0x37:0xaf,0x16:0x07,0x29:0x39,0x36:0xaf,0x18:0x1c,0x32:0xf5}
def actor_palette(kind,floor=0):
    index=byte(0xa130+kind)&3
    # Boss reveal installs DB67 for the wizard; the corridor uses DB54.
    address=0xdb67 if kind==6 else 0xdb48+4*(kind-3 if 3<=kind<=7 else floor) if index==3 else 0xdbef+index*4
    return (0x28,)+tuple(NES_TO_UZE[byte(address+i)] for i in range(1,4))
THOMAS_RECORDS=(37,39,41,43,47,45,53,51,49,55,57,61,69,73,71,75, None,63,65,67)
def thomas_pose(frame):
    if frame==16:return pose(9,4)
    image=background_actor(THOMAS_RECORDS[frame])
    # The background writes include absolute NES jump positions. Normalize
    # airborne canvases here; the existing port's jump physics positions them.
    bottom=184
    if frame in (10,11,12,13,14,17,18,19):
        # $A8C4 sets actor Y before $A900 selects the decremented state.
        # Keep the ROM's pixel offset within each pose, including transparent
        # bottom rows, rather than aligning the lowest opaque pixel.
        height={57:3,61:11,63:15,65:19,69:27,67:23,71:27,73:27}[THOMAS_RECORDS[frame]]
        bottom=184-height
    return image.crop((104,bottom-48,144,bottom)),24


def sprite_palette(index,floor=1):
    """Actual OAM palette, including the floor-specific palette-three patch."""
    address=0xdb48+4*floor if index==3 else 0xdbef+index*4
    return (0x28,)+tuple(NES_TO_UZE[byte(address+i)] for i in range(1,4))


def floor_two_ball(kind):
    """$B362/$B37D/$B3D0 use custom OAM, not the generic pose table."""
    image=Image.new('P',(40,48),0x28)
    palette=sprite_palette(1 if kind==13 else 3)
    for x,y,pattern,flip in ([(0,0,0xd9,0),(8,0,0xda,3),(0,8,0xda,0),(8,8,0xd9,3)] if kind==13 else
        [(0,0,0xe3,0),(8,0,0xe3,1),(0,8,0xe3,2),(8,8,0xe3,3)] if kind==12 else
        [(0,0,0xe1,0),(8,0,0xe1,1),(0,8,0xe2,0),(8,8,0xe2,1)]):
        raw=tile(pattern,palette)
        raw=bytes(raw[(7-j if flip&2 else j)*8+(7-i if flip&1 else i)] for j in range(8) for i in range(8))
        image.paste(Image.frombytes('P',(8,8),raw),(x,y))
    return image,8


def dragon_pose(phase,count):
    """Execute original OAM generation, retaining body and hatch/vanish layers.

    Fire is rendered separately because it extends40 pixels to the left.
    """
    from nes_staff_reference import cpu,call
    c=cpu();m=c.memory
    for i in range(7):m[0x3c2+i]=i
    m[0x80]=1;m[0x87]=14;m[0x9f]=1;m[0x8e]=128;m[0xb0]=137
    m[0x4b8]=phase;m[0xc7]=count
    call(c,0xb2c8)
    image=Image.new('P',(40,48),0x28)
    sprites=[]
    for base,size in [(0x600,m[0x4b]),(0x6d0,m[0x4c] if phase!=3 else 0)]:
        sprites += [m[base+i:base+i+4] for i in range(0,size,4)]
    # First OAM entry has priority, including the original body's front layer.
    for y,pattern,attr,x in reversed(sprites):
        raw=tile(pattern,sprite_palette(attr&3))
        for j in range(8):
            for i in range(8):
                color=raw[(7-j if attr&128 else j)*8+(7-i if attr&64 else i)]
                xx=x+i-116;yy=y+j-137
                if color!=0x28 and 0<=xx<40 and 0<=yy<48:image.putpixel((xx,yy),color)
    return image,12


def dragon_effects(phase,count):
    from nes_staff_reference import cpu,call
    c=cpu();m=c.memory
    for i in range(7):m[0x3c2+i]=i
    m[0x80]=1;m[0x87]=14;m[0x9f]=1;m[0x8e]=128;m[0xb0]=137
    m[0x4b8]=phase;m[0xc7]=count
    call(c,0xb2c8)
    return [m[0x6d0+i:0x6d4+i] for i in range(0,m[0x4c],4)]

def moth_pose(phase,palette=None):
    image=Image.new('P',(40,48),0x28)
    if palette is None:palette=sprite_palette(3,3)
    for x,pattern in ((8,0xde+phase),(0,0xdd+phase)):
        image.paste(Image.frombytes('P',(8,8),tile(pattern,palette)),(x,0))
    return image,8


def moth_lamp_pose():
    """Native $BA3A four-sprite moth box, with its overlapping tile halves."""
    from nes_staff_reference import cpu,call
    c=cpu();m=c.memory;m[0x5a]=0x2a;m[0x5b]=0xac
    m[0x95]=128;m[0xa6]=1;m[0x450]=112
    call(c,0xba3a);assert m[0x4d]==16
    out=Image.new('P',(12,13),40)
    # First OAM entries take priority; render them last.
    for i in reversed(range(0,16,4)):
        y,pattern,attr,x=m[0x730+i:0x734+i];pixels=tile(pattern,sprite_palette(attr&3,3))
        for yy in range(8):
            for xx in range(8):
                color=pixels[(7-yy if attr&128 else yy)*8+(7-xx if attr&64 else xx)]
                dx=x-122+xx;dy=y-112+yy
                if color!=40 and 0<=dx<12 and 0<=dy<13:out.putpixel((dx,dy),color)
    return out
