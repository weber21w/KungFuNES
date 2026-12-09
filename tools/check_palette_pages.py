"""Check every prepared sprite pair against each floor's resident codebook."""
import argparse
import json
import subprocess
from tempfile import TemporaryDirectory
from pathlib import Path
from packed_game_reference import values
from packed_palette import actor_palettes, fixed_pairs

root=Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser()
parser.add_argument('--elf',type=Path,help='Also check the linked Tom-Tom fixed-hit shortcut')
args=parser.parse_args()
generated=(root/'.build/4bpp-game/palette.inc').read_text()
base=values('KfuPalette',generated)
extras=values('KfuExtraPairs',generated)
pages=values('KfuExtraPages',generated)
blue=values('KfuSpriteBluePairs',generated)
palettes=actor_palettes(root)
assert len(base)==len(fixed_pairs(root))*2<=256
assert len(pages)==10
checked=0
counts=[]
for floor,actors in enumerate(((0,1,2),(0,1,3,4),(0,1,5),(0,1,4,6,8),(0,1,4,7))):
    offset,count=pages[floor*2:floor*2+2]
    resident=base+extras[offset:offset+count*2]
    assert len(resident)==len(base)+count*2 and len(resident)<=256
    counts.append(len(resident)//2)
    for actor in actors:
        colors=[217]+palettes[actor*4+1:actor*4+4]
        for key in range(16):
            code=blue[actor*16+key]
            assert code%2==0
            assert resident[code:code+2]==[colors[key>>2],colors[key&3]],(floor,actor,key,code)
            checked+=1
print(f'PASS {checked} prepared sprite pairs across five floors; resident pair counts {counts}, no color changes.')

if args.elf:
    symbols={}
    for line in subprocess.check_output(['avr-nm','-S',str(args.elf)],text=True).splitlines():
        fields=line.split()
        if len(fields)==4:
            address,size,_,name=fields
            symbols[name]=(int(address,16),int(size,16))
    with TemporaryDirectory() as directory:
        path=Path(directory)/'flash.bin'
        subprocess.run(['avr-objcopy','-j','.text','-O','binary',str(args.elf),str(path)],check=True)
        flash=path.read_bytes()
    def linked(name):
        address,size=symbols[name]
        return flash[address:address+size]
    fixed=linked('KfuPalette')
    assert len(fixed)==158 and fixed==bytes(base)
    colors=[217,*linked('gripperPalettes')[17:20]]
    assert colors[1:]==palettes[17:20]
    codes=linked('KfuSpriteBluePairs')[64:80]
    assert len(codes)==16
    for key,code in enumerate(codes):
        pair=bytes((colors[key>>2],colors[key&3]))
        first=next((offset for offset in range(0,len(fixed),2) if fixed[offset:offset+2]==pair),None)
        assert (code if code<len(fixed) else None)==first,(key,code,first)
    print('PASS linked Tom-Tom row: every fixed shortcut returns the first match, with exact dynamic misses.')
    seeds=linked('KfuPaletteHashSeeds')
    position=5
    assert linked('KfuExtraPages')==bytes(pages)
    voice_bank=root/'.build/voice-bank'
    manifest=json.loads((voice_bank/'manifest.json').read_text())
    rules=next(section for section in manifest['actor_sections'] if section['name']=='rules')
    # ScenePaletteReset reads the resident extra pairs from rule offset 608.
    start=rules['offset']+608
    assert 608+len(extras)<=rules['bytes']
    assert (voice_bank/'voices.bin').read_bytes()[start:start+len(extras)]==bytes(extras)
    rows=values('KfuPairRows',generated)
    assert linked('KfuPairRows')==bytes(rows)
    cross_row_codes=[(lo+hi*2-1)&255 for lo,hi in zip(rows[::2],rows[1::2]) if hi&128]
    for floor in range(5):
        offset,count=pages[floor*2:floor*2+2]
        resident=base+extras[offset:offset+2*count]
        cache=[0]*64
        for code in [*range(len(base),len(resident),2),*cross_row_codes]:
            start=((resident[code]*45)^resident[code+1])&63
            slot=next((start+i)&63 for i in range(64) if not cache[(start+i)&63])
            cache[slot]=code+1
        assert seeds[floor]==position-5
        decoded=[]
        for _ in range(8):
            mask=seeds[position]
            position+=1
            for bit in range(8):
                if mask&(1<<bit):
                    assert seeds[position]
                    decoded.append(seeds[position])
                    position+=1
                else:
                    decoded.append(0)
        assert decoded==cache,floor
    assert position==len(seeds)
    print('PASS all five linked palette hash seeds.')
