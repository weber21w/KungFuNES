"""Extend the existing stage bank with the original NES decimal glyphs."""
from pathlib import Path
import re
from nes_sprite_reference import chr_data,prg
from extract_nes import decode_tile
ROOT=Path(__file__).resolve().parents[1]
s=(ROOT/'data/tiles.inc').read_text()
base=int(re.search(r'#define STAGETILES_SIZE (\d+)',s)[1])
s=s.replace(f'#define STAGETILES_SIZE {base}',f'#define STAGETILES_SIZE {base+10}\n#define DIGIT_TILE_BASE {base}')
m=re.search(r'(const unsigned char stageTiles\[\] PROGMEM\s*=\s*\{)(.*?)(\};)',s,re.S)
glyphs=[]
for digit in range(10):
    pixels=[246 if p==1 else 0 for p in decode_tile(chr_data[(256+digit)*16:(257+digit)*16])]
    glyphs.append(','.join(map(str,pixels))+',')
s=s[:m.end(2)]+'\n'+ '\n'.join(glyphs)+'\n'+s[m.end(2):]
# The source sheet carries 24 unused patterns between the ceiling and HUD.
# Keep color/blank indices 0..2 stable, remap every map and decimal base, and
# assert that none of the removed patterns is referenced by a scene map.
from build_player_background import array
removed=set(range(90,114));remap={i:i-(24 if i>=114 else 0) for i in range(170) if i not in removed}
for name in re.findall(r'const unsigned char (\w+)\[\]',s):
    if name=='stageTiles':continue
    values=array(name,s);assert not (set(values[2:])&removed)
    values=values[:2]+[remap[v] for v in values[2:]]
    s=re.sub(r'(const unsigned char '+name+r'\[\] PROGMEM\s*=\s*\{).*?\};',lambda m:m[1]+','.join(map(str,values))+'};',s,flags=re.S)
pixels=array('stageTiles',s)
pixels=[v for i in range(170) if i not in removed for v in pixels[i*64:i*64+64]]
s=re.sub(r'(const unsigned char stageTiles\[\] PROGMEM\s*=\s*\{).*?\};',lambda m:m[1]+','.join(map(str,pixels))+'};',s,flags=re.S)
s=s.replace('#define STAGETILES_SIZE 170','#define STAGETILES_SIZE 146').replace('#define DIGIT_TILE_BASE 160','#define DIGIT_TILE_BASE 136')
# Eight existing bar cells represent1..8 HP, not0..7. The compact HUD
# uses black for empty pixels instead of the source sheet's pale placeholders.
pixels=array('stageTiles',s);hud=array('hud_tiles',s)[2:]
for start,color in ((6,7),(37,103)):
    for amount in range(1,9):
        tile=hud[start+amount-1]
        pixels[tile*64:(tile+1)*64]=[color if x<amount else 0 for y in range(8)for x in range(8)]
# Native background glyphs, recolored through the original HUD palettes.
for positions,letters,color in ((range(6),(25,21,10,34,14,27),7),
                               (range(32,37),(14,23,14,22,34),103),
                               (range(14,18),(29,18,22,14),7),
                               (range(23,27),(15,21,24,27),103)):
    for position,letter in zip(positions,letters):
        tile=hud[position]
        pixels[tile*64:(tile+1)*64]=[color if p==1 else 0 for p in decode_tile(chr_data[(256+letter)*16:(257+letter)*16])]
for position,letter,palette in ((21,0xd6,(0,7,175,0)),(22,20,(0,246,7,0))):
    tile=hud[position]
    pixels[tile*64:(tile+1)*64]=[palette[p]for p in decode_tile(chr_data[(256+letter)*16:(257+letter)*16])]
# Compact HUD: reuse obsolete source cells for the native dragon and the
# first red score digits; append replacement FLOOR letters below.
from nes_sprite_reference import tile as native_tile
for slot,pattern in zip((107,109,111),(0x5b,0xbc,0xbd)):
    pixels[slot*64:(slot+1)*64]=list(native_tile(pattern,(0,175,7,57)))
red_slots=[112,113]+list(range(146,154))
for digit,slot in enumerate(red_slots):
    glyph=[7 if v==1 else 0 for v in decode_tile(chr_data[(256+digit)*16:(257+digit)*16])]
    if slot*64==len(pixels):pixels.extend(glyph)
    else:pixels[slot*64:(slot+1)*64]=glyph
# Restore L/O/R without overwriting dragon or red score artwork.
for letter in (21,24,27):
    pixels.extend(103 if v==1 else 0 for v in decode_tile(chr_data[(256+letter)*16:(257+letter)*16]))
# White slash separating current and total floor digits.
pixels.extend(246 if 1<=y<=6 and x in (7-y,8-y) else 0 for y in range(8)for x in range(8))
s=s.replace('#define STAGETILES_SIZE 146','#define STAGETILES_SIZE 158')
s+='\nconst unsigned char redScoreTiles[] PROGMEM={'+','.join(map(str,red_slots))+'};\n'
s+='\n#define HUD_LIFE_TILE 108\n#define HUD_DRAGON_TILE0 107\n#define HUD_DRAGON_TILE1 109\n#define HUD_DRAGON_TILE2 111\n#define HUD_F_TILE 110\n#define HUD_PLAYER_BAR 96\n#define HUD_ENEMY_BAR 118\n'
hudmap=[1]*64
hudmap[:6]=hud[:6];hudmap[33:38]=hud[32:37];hudmap[24:28]=hud[14:18]
hudmap[20]=108;hudmap[32+19:32+22]=[107,109,111];hudmap[32+24:32+29]=[110,154,155,155,156]
hudmap[32+30]=157;hudmap[32+31]=141
s+='const unsigned char compactHud[] PROGMEM={'+','.join(map(str,hudmap))+'};\n'
s=re.sub(r'(const unsigned char stageTiles\[\] PROGMEM\s*=\s*\{).*?\};',lambda m:m[1]+','.join(map(str,pixels))+'};',s,flags=re.S)
# Native orange/black round panel, with dynamic player/floor digits.
glyphs=[1,2,3,4,5,255,20,25,21,10,34,14,27,15,24,13,16,22,31]
menu=[]
for tile in glyphs:
    pixels=decode_tile(chr_data[(256+tile)*16:(257+tile)*16]);assert set(pixels)<={1,3}
    menu.extend([2,0,103]+[sum((pixels[y*8+x]==1)<<(7-x) for x in range(8)) for y in range(8)])
banner=[255,1,20,25,21,10,34,14,27,255,1,20,15,21,24,24,27,255]
ready=[255,27,14,10,13,34,255]
s+='\n#define ROUND_MENU_TILES 16\n#define GAMEOVER_MENU_TILES '+str(len(glyphs))+'\n'
gameover=list(prg[0x8167-0x8000:0x8167-0x8000+20]);gameover[1]=1
assert prg[0x8163-0x8000:0x8167-0x8000]==bytes([0x22,0x22,0x26,0x14])
for name,values in [('roundMenu',menu),('roundBanner',[glyphs.index(t)for t in banner]),('roundReady',[glyphs.index(t)for t in ready]),('gameOverPanel',[glyphs.index(t)for t in gameover])]:
    s+='const unsigned char '+name+'[] PROGMEM={'+','.join(map(str,values))+'};\n'
(ROOT/'data/stage-hud.inc').write_text('/* Generated by tools/build_stage_hud.py. */\n'+s)
print('Stage HUD: original decimal glyphs, 158 source tiles; 24 unreferenced source patterns omitted.')
