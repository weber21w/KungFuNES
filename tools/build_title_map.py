"""Losslessly pack the title tile map; decoder copies from already-written VRAM."""
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[1]
s=(ROOT/'data/title.inc').read_text();body=re.search(r'map_title\[\].*?\{(.*?)\};',s,re.S)[1]
values=[int(n,0) for n in re.findall(r'0x[0-9a-fA-F]+|\b\d+\b',body)]
assert values[:2]==[32,22];data=values[2:];assert len(data)==704 and max(data)<128
packed=[];i=0
while i<len(data):
    length,distance=0,0
    for back in range(1,min(i,255)+1):
        n=0
        while n<127 and i+n<len(data) and data[i+n]==data[i+n-back]:n+=1
        if n>length:length,distance=n,back
    if length>=3:packed.extend((128+length,distance));i+=length
    else:packed.append(data[i]);i+=1
# Independent decoder and bounds proof before writing the generated asset.
out=[];i=0
while i<len(packed):
    token=packed[i];i+=1
    if token<128:out.append(token)
    else:
        back=packed[i];i+=1;assert 0<back<=len(out)
        for _ in range(token&127):out.append(out[-back])
assert out==data
(ROOT/'data/title-map.inc').write_text('/* Generated losslessly by tools/build_title_map.py. */\nconst unsigned char titleMapPacked[] PROGMEM={'+','.join(map(str,packed))+'};\n')
print(f'Title map: {len(data)} -> {len(packed)} bytes, exact tile-map round trip.')
