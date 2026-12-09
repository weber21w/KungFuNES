"""Preserve game tables/macros while replacing only the four bitmap banks."""
from pathlib import Path
import re
from build_player_background import array
from nes_stage_reference import floor_one_post_rows
root=Path(__file__).resolve().parents[1]
from packed_palette import SOURCES,actor_palettes,fixed_pairs,PACKED_STAGE_OMIT,packed_stage_indices
sources=SOURCES
palettes=actor_palettes(root)
pairs=fixed_pairs(root)
assert len(pairs)<128
codes={p:2*i for i,p in enumerate(pairs)}
out=root/'.build/4bpp-game';out.mkdir(exist_ok=True)
for file,name in sources:
    source=(root/f'data/{file}.inc').read_text();pixels=array(name,source)
    packed=[codes[p] for p in zip(pixels[::2],pixels[1::2])]
    assert [c for code in packed for c in pairs[code//2]]==pixels
    if file=='player-background':
        records=array('playerBgMap',source)
        offsets=[int(v) for v in re.findall(r'\d+',re.search(r'playerBgOffsets\[\].*?\{(.*?)\}',source,re.S)[1])]
        keep={0,1,2,3,len(pixels)//64-2,len(pixels)//64-1}
        for f in [0,1,2,3,6,8,15]:
            for face in range(2):
                o=offsets[f*2+face];size=records[o]
                keep.update(records[o+3:o+3+(size&15)*(size>>4)])
        ids=sorted(keep);remap={old:new for new,old in enumerate(ids)}
        packed=[v for t in ids for v in packed[t*32:t*32+32]]
        new_records=[];new_offsets=[]
        for f in [0,1,2,3,6,8,15]:
            for face in range(2):
                new_offsets.append(len(new_records));o=offsets[f*2+face];size=records[o]
                new_records+=records[o:o+3] if f<10 or f==15 else [0,0,0]
                if f in (0,1,2,3,6,8,15):new_records += [remap[t]for t in records[o+3:o+3+(size&15)*(size>>4)]]
        source=re.sub(r'(playerBgOffsets\[\].*?\{).*?(\})',lambda m:m[1]+','.join(map(str,new_offsets))+m[2],source,flags=re.S)
        source=re.sub(r'(playerBgMap\[\].*?\{).*?(\})',lambda m:m[1]+','.join(map(str,new_records))+m[2],source,flags=re.S)
        source=re.sub(r'(#define STAIR_BG_TILE(?:_RIGHT)? )(\d+)',lambda m:m[1]+str(remap[int(m[2])]),source)
        source=re.sub(r'(#define PLAYER_BG_TILE_COUNT )\d+',lambda m:m[1]+str(len(ids)),source)
    menu=[]
    if file in ('title','clear'):
        count=54 if file=='title' else len(pixels)//64
        for t in range(count):
            tile=pixels[t*64:t*64+64];colors=sorted(set(tile));n=2 if len(colors)<=2 else 4
            colors+= [colors[0]]*(n-len(colors));menu.extend([n]+colors)
            bits=1 if n==2 else 2
            for i in range(0,64,8//bits):
                menu.append(sum(colors.index(tile[i+j])<<(8-bits*(j+1)) for j in range(8//bits)))
        decoded=[];cursor=0
        for _ in range(count):
            n=menu[cursor];pal=menu[cursor+1:cursor+1+n];cursor+=1+n
            bits=1 if n==2 else 2
            for _ in range(8*bits):
                value=menu[cursor];cursor+=1
                decoded.extend(pal[(value>>shift)&((1<<bits)-1)]for shift in range(8-bits,-1,-bits))
        assert decoded==pixels[:count*64] and cursor==len(menu)
        packed=packed[count*32:] if file=='title' else [0]
        (out/(file+'-menu.inc')).write_text(('#define KFU_CLEAR_MENU_TILES '+str(count)+'\n' if file=='clear' else '')+'const uint8_t Kfu'+file.title()+'Menu[] PROGMEM={'+','.join(map(str,menu))+'};\n')
    if file=='stage-hud':
        for scroll in ('ceiling_decor_scroll','ceiling_post_scroll'):
            values=array(scroll,source);w,h=values[:2];original=values[2:]
            compact=original[:8*w]
            assert all(original[row*w+x]==compact[(row&7)*w+((x+(row>>3))&(w-1))] for row in range(h) for x in range(w))
            source=re.sub(r'(const unsigned char '+scroll+r'\[\] PROGMEM\s*=\s*\{).*?\};',lambda m:m[1]+','.join(map(str,[w,8]+compact))+'};',source,flags=re.S)
        # These floor-top pixels already live in the middle-band bank;
        # solid white tile2 is unused by every active packed stage map.
        removed=PACKED_STAGE_OMIT
        ids=packed_stage_indices(len(packed)//32)
        active=('roof_scroll','ceiling_edge','ceiling_decor_scroll','ceiling_post_scroll','ceiling_bottom','floor_decor_scroll','hud_tiles','compactHud','redScoreTiles')
        remap={old:new for new,old in enumerate(ids)}
        for digit in range(10):
            assert packed[(136+digit)*32:(137+digit)*32]==packed[(126+digit)*32:(127+digit)*32]
            remap[136+digit]=remap[126+digit]
        for stage_map in active:
            values=array(stage_map,source)
            header=2 if stage_map not in ('compactHud','redScoreTiles') else 0
            assert not(set(values[header:])&removed),(stage_map,removed&set(values[2:]))
            source=re.sub(r'(const unsigned char '+stage_map+r'\[\] PROGMEM\s*=\s*\{).*?\};',lambda m:m[1]+','.join(map(str,values[:header]+[remap[v]for v in values[header:]]))+'};',source,flags=re.S)
        source=re.sub(r'(#define HUD_(?:LIFE_TILE|DRAGON_TILE[012]|F_TILE|PLAYER_BAR|ENEMY_BAR) )(\d+)',lambda m:m[1]+str(remap[int(m[2])]),source)
        source=re.sub(r'(#define DIGIT_TILE_BASE )([0-9]+)',lambda m:m[1]+str(remap[int(m[2])]),source)
        source=re.sub(r'(#define STAGETILES_SIZE )([0-9]+)',lambda m:m[1]+str(len(ids)),source)
        packed=[v for i in ids for v in packed[i*32:i*32+32]]
    if file=='title':
        title_map=array('map_title',source)
        title_flash=packed
    align=32
    source,replacements=re.subn(r'const unsigned char '+name+r'\[\]\s*PROGMEM\s*=\s*\{.*?\};','const unsigned char '+name+'[] __attribute__((section(".text.kfu4_assets"),aligned('+str(align)+')))={'+','.join(map(str,packed))+'};',source,flags=re.S)
    assert replacements==1,(file,name,replacements)
    (out/f'{file}.inc').write_text(source)
(out/'palette.inc').write_text('#define KFU_FIXED_PAIRS '+str(len(pairs))+'\nconst uint8_t KfuPalette[] PROGMEM={'+','.join(str(c) for p in pairs for c in p)+'};\n')
print(f'Packed four game banks with {len(pairs)} exact color pairs')

# Preserve the renderer's band, fine-scroll, then column order.
from nes_sprite_reference import chr_data,prg
from extract_nes import decode_tile
joist_patterns=[];joist_map=[]
for row in floor_one_post_rows():
    for fine in range(8):
        for col in range(8):
            tile=bytes(row[y][(col*8+fine+x)&63]for y in range(8)for x in range(8))
            if tile not in joist_patterns:joist_patterns.append(tile)
            joist_map.append(joist_patterns.index(tile))
joist_pairs={p for tile in joist_patterns for p in zip(tile[::2],tile[1::2])}
# Extra sprite pairs have fixed slots within a floor-specific palette page.
# Floors can reuse slots because their exclusive actors never share a scene.
extra_pages=[];page_codes=[]
# The dragon palette has identical codes on both hazard pages. Snake-only
# and upper-floor magic colors can then occupy the same remaining slots.
common_hazard={(a,b) for a in [217]+palettes[17:20]
               for b in [217]+palettes[17:20]}-set(pairs)
for selected in ([2],[5],[3,4],[4,6,8],[4,7]):
    wanted=set()
    for index in selected:
        pal=[217]+palettes[index*4+1:index*4+4]
        wanted.update((a,b) for a in pal for b in pal)
    if selected==[2]:
        wanted.update(joist_pairs)
        staff_colors=[0,103,131,217,227,246,10,240]
        wanted.update((a,b)for a in staff_colors for b in staff_colors)
    extra=sorted(wanted-set(pairs))
    if 4 in selected:
        extra=sorted(common_hazard)+sorted(set(extra)-common_hazard)
    extra_pages.append(extra)
    page_codes.append(codes|{pair:(len(pairs)+i)*2 for i,pair in enumerate(extra)})
assert all(len(pairs)+len(page)<128 for page in extra_pages)
extra_pixels=[];page_ranges=[]
for page in extra_pages:
    page_ranges.extend([len(extra_pixels),len(page)])
    extra_pixels.extend(c for pair in page for c in pair)
page_ranges=page_ranges[:2]+page_ranges[4:6]+page_ranges[2:4]+page_ranges[6:10]
assert max(page_ranges)<256
# Append native border tiles without growing the global pair prefix. Its
# two additional pairs belong only to floor1's prepared palette page.
p=out/'stage-hud.inc';stage=p.read_text()
m=re.search(r'(const unsigned char stageTiles\[\].*?=\{)(.*?)(\};)',stage,re.S)
raw=[int(v)for v in m[2].split(',')];base=len(raw)//32
post_codes=page_codes[0]
existing={bytes(c for code in raw[i:i+32]for c in pairs[code//2]):i//32 for i in range(0,len(raw),32)}
resolved=[];added=0
for tile in joist_patterns:
    if tile not in existing:
        existing[tile]=len(raw)//32;raw.extend(post_codes[p]for p in zip(tile[::2],tile[1::2]));added+=1
    resolved.append(existing[tile])
assert len(raw)//32<=256
stage=stage[:m.start(2)]+','.join(map(str,raw))+stage[m.end(2):]
stage=re.sub(r'(#define STAGETILES_SIZE )\d+',lambda m:m[1]+str(len(raw)//32),stage)
post_map=[8,24]+[resolved[i]for i in joist_map]
# stageTiles and floor_posts_scroll retain their assembly layout.
assert base==144 and len(raw)==6240 and len(post_map)==194
stage+='\nconst unsigned char floor_posts_scroll[] PROGMEM={'+','.join(map(str,post_map))+'};\n'
p.write_text(stage)
# Emit the same flash sections and alignment as the gameplay asset layout.
# The first 54 title tiles are packed separately into the SPI payload.
flash_assets = [('map_title', title_map), ('titleTiles', title_flash)]
stage_maps = ('roof_scroll', 'ceiling_edge', 'ceiling_decor_scroll', 'ceiling_post_scroll',
              'ceiling_bottom', 'floor_top', 'floor_decor_scroll', 'hud_tiles')
flash_assets += [(name, array(name, stage)) for name in stage_maps]
flash_assets.append(('stageTiles', raw))
flash_assets += [(name, array(name, stage)) for name in (
    'redScoreTiles', 'compactHud', 'roundMenu', 'roundBanner', 'roundReady',
    'gameOverPanel', 'floor_posts_scroll')]
lines = ['/* Generated by tools/build_4bpp_game.py. */']
for name, values in flash_assets:
    lines.append(f'.global {name}')
    if name in ('titleTiles', 'stageTiles'):
        section = '.section .text.kfu4_assets'
        if name == 'titleTiles':
            section += ',"a",@progbits'
        lines.extend((section, '.p2align 5'))
    else:
        lines.append(f'.section .progmem.data.{name},"a",@progbits')
    lines.extend((f'.type {name}, @object', f'.size {name}, {len(values)}', f'{name}:'))
    lines.extend('\t.byte '+','.join(map(str,values[i:i+16])) for i in range(0,len(values),16))
(out/'title-stage-avr.inc').write_text('\n'.join(lines)+'\n')
print('First-floor joists:',added,'new tiles,',len(joist_map),'map bytes')

with (out/'palette.inc').open('a') as f:
    f.write('#define KFU_BLUE_PAIR '+str(codes[(217,217)])+'\n#define KFU_BLACK_PAIR '+str(codes[(0,0)])+'\n#define KFU_GOLD_PAIR '+str(codes[(103,103)])+'\n')
    blue=[]
    for index in range(len(palettes)//4-1):
        pal=[217]+palettes[index*4+1:index*4+4]
        lookup=page_codes[0 if index==2 else 1 if index==5 else 4 if index==7 else 3 if index>=6 else 2]
        blue.extend(lookup[(pal[key>>2],pal[key&3])] for key in range(16))
    assert palettes[-4:]==palettes[4:8]
    f.write('const uint8_t KfuSpriteBluePairs[] PROGMEM={'+','.join(map(str,blue))+'};\n')
    floor_pairs=[codes[((bg,103,227,131)[key>>2],(bg,103,227,131)[key&3])] for bg in (0,103) for key in range(16)]
    f.write('const uint8_t KfuGripperFloorPairs[] PROGMEM={'+','.join(map(str,floor_pairs))+'};\n')
    for name,values in [('KfuExtraPairs',extra_pixels),('KfuExtraPages',page_ranges)]:
        f.write('const uint8_t '+name+'[] PROGMEM={'+','.join(map(str,values))+'};\n')

common_colors=[0,103,131,217,227,246,10,240]
fixed_colors=common_colors+sorted({c for pair in pairs for c in pair}-set(common_colors))
colors=fixed_colors+sorted((set(palettes)-{40})-set(fixed_colors))
rank={c:i for i,c in enumerate(colors)}
with (out/'palette.inc').open('a') as f:
    f.write('const uint8_t KfuSpriteColorRanks[] PROGMEM={'+','.join(str(rank[c]) for i in range(len(palettes)//4-1) for c in palettes[i*4+1:i*4+4])+'};\n')
assert set(palettes)-{40} <= rank.keys()
common_index=[codes[(a,b)] for a in common_colors[:6] for b in common_colors[:6]]
row_ranges=[]
for color in fixed_colors:
    indices=[i for i,pair in enumerate(pairs) if pair[0]==color]
    assert not indices or indices==list(range(indices[0],indices[0]+len(indices)))
    seed=False
    if indices:
        last=indices[-1]
        seed=last+1==len(pairs) or (pairs[last][1],pairs[last+1][0]) not in codes
    # Count bit7 is an exact cache hint for the cross-row odd pair. The
    # last fixed row crosses into the active page, so seed it on every page.
    row_ranges.extend([indices[0]*2 if indices else 0,len(indices)|(128 if seed else 0)])
# Runtime reset seeds the extra page and marked fixed-row boundaries.
# Preserve an empty hash slot while building these exact cache entries.
assert all(len(page)+sum(bool(row_ranges[i]&128)for i in range(1,len(row_ranges),2))<64 for page in extra_pages)
with (out/'palette.inc').open('a') as f:
    f.write('#define KFU_PAIR_COLORS '+str(len(fixed_colors))+'\n#define KFU_BLUE_RANK '+str(rank[217])+'\n')
    # A collision-free 128-entry rank table replaces the sparse 256-entry map.
    color_hash=lambda c:(c^(c>>4))&127
    hashed_colors=colors
    assert len({color_hash(c) for c in hashed_colors})==len(hashed_colors)
    color_ranks=[255]*128
    for c in hashed_colors:color_ranks[color_hash(c)]=rank[c]
    for c in range(256):
        r=color_ranks[color_hash(c)]
        assert (r if r!=255 and colors[r]==c else 255)==rank.get(c,255)
    for name,values in [('KfuColorRank',color_ranks),('KfuRankColors',colors),('KfuCommonPairIndex',common_index),('KfuPairRows',row_ranges)]:
        f.write('const uint8_t '+name+'[] PROGMEM={'+','.join(map(str,values))+'};\n')

def packed_patterns(raw):
    result=[]
    for i in range(0,len(raw),16):
        values=[]
        for low,high in zip(raw[i:i+16:2],raw[i+1:i+16:2]):
            pixels=[((low>>bit)&1)|(((high>>bit)&1)<<1)for bit in range(7,-1,-1)]
            values.extend(sum(pixels[x+j]<<(6-j*2)for j in range(4))for x in (0,4))
        result.append(tuple(values))
    return result
text=(root/'data/grippers.inc').read_text();unique=[];lookup={}
def intern(patterns):
    result=[]
    for pattern in patterns:
        if pattern not in lookup:lookup[pattern]=len(unique);unique.append(pattern)
        result.append(lookup[pattern])
    return result
mapping=intern(packed_patterns(array('gripperTiles2bpp',text)))
player_map=intern(packed_patterns(array('playerTiles2bpp',(root/'data/player.inc').read_text())))
assert max(player_map)<256 and max(mapping)<256
hazard_map=intern(packed_patterns(array('hazardTiles2bpp',text)))
assert len(unique)<=512
frames=[int(n)for n in re.findall(r'\d+',re.search(r'gripperFrames\[\]\[30\] PROGMEM\s*=\s*\{(.*?)\};',text,re.S)[1])]
# Keep common sprites, every floor-two effect and BOTH moth poses in flash.
# Wizard-only patterns can use guarded SPI reads: there is one wizard, versus
# five simultaneous moths. All368 exact patterns remain in the package.
promote={hazard_map[t]for t in array('dragonFireTiles',text)}|{
    hazard_map[int(re.search(r'#define CONFETTI_TILE (\d+)',text)[1])]}
wizard={hazard_map[t]for t in frames[56*30:63*30]if t}
moths={hazard_map[t]for t in frames[63*30:65*30]if t}
giant_fall={hazard_map[t]for t in frames[52*30:53*30]if t}
other_hazards={hazard_map[t]for i,t in enumerate(frames)if i>=32*30 and not 52*30<=i<53*30 and t}
cold_giant_fall={v for v in giant_fall-other_hazards if v>=256}
assert len(cold_giant_fall)==5
giant_attacks={hazard_map[t]for t in frames[44*30:52*30]if t}
other_attacks={hazard_map[t]for i,t in enumerate(frames)if i>=32*30 and not 44*30<=i<53*30 and t}
unique_giant_attacks=sorted(v for v in giant_attacks-other_attacks if v>=256)
assert len(unique_giant_attacks)==16
# One boss can afford guarded reads; walking and common crowd sprites stay hot.
cold_giant_attacks=set(unique_giant_attacks)
cold_tomtom_jump={hazard_map[t]for t in frames[53*30:56*30]if t and hazard_map[t]>=256}
assert len(cold_tomtom_jump)==12
hot_ids=((set(range(311))-wizard)|promote|moths)-cold_giant_fall-cold_giant_attacks-cold_tomtom_jump
assert len(hot_ids)==267 and set(range(256))<=hot_ids
# Sparse common tiles decode from flash into the existing16-byte blit buffer.
# Keep all29 walking/falling fast-path patterns raw and in their old positions.
# Common8-bit maps still occupy indices0..255; hazard maps have a high bit.
critical_hazards={hazard_map[t]for t in frames[37*30:38*30]if t}
player_frames=[int(n)for n in re.findall(r'\d+',re.search(r'playerFrames\[\]\[30\] PROGMEM\s*=\s*\{(.*?)\};',(root/'data/player.inc').read_text(),re.S)[1])]
critical_attacks={player_map[t]for t in player_frames[7*30:8*30]if t}
narrow_ids={i for i in range(29,256)if i not in critical_hazards|critical_attacks and sum(bool(b)for b in unique[i])<=8}
wide_ids={i for i in range(29,256)if i not in critical_hazards|critical_attacks and 8<sum(bool(b)for b in unique[i])<=10}
assert len(narrow_ids)==56 and len(wide_ids)==27
sparse_ids=narrow_ids|wide_ids
sparse_first=256-len(sparse_ids)
# Preserve the existing ordering of private/counter patterns before the
# common bank is moved to SPI below. The first29 walking/fall patterns
# and eleven high-bank hot patterns remain direct ROM sources.
private_player=set(player_map)-set(mapping)-set(hazard_map)
rare_order=[]
for frame in (16,15,19,18,17,12,11,10,13,14,4,5):
    for tile in player_frames[frame*30:(frame+1)*30]:
        pattern=player_map[tile]
        if pattern in private_player and pattern>=29 and pattern not in sparse_ids|critical_attacks and pattern not in rare_order:rare_order.append(pattern)
common_cold=set(rare_order[:23]);assert len(common_cold)==23
boss_counter={mapping[t]for t in frames[10*30:25*30]if t}
crowd={mapping[t]for t in frames[:10*30]if t}|{hazard_map[t]for f in list(range(32,42))+list(range(53,56))+[63,64]for t in frames[f*30:(f+1)*30]if t}
rare_counter=sorted(boss_counter-crowd-sparse_ids-common_cold-critical_attacks-set(range(29)))
assert len(rare_counter)>=10,(sorted(boss_counter),len(crowd))
# Native first-floor posts need51 packed tiles. Move generic common patterns
# to the guarded16-byte SPI path, alongside the existing extended cold bank.
# Dedicated walking/fall blits retain their29 ROM patterns. Qualify complete
# crowded frames after changing this partition; symbol sizes are insufficient.
common_cold.update(set(range(29,256))-sparse_ids)
common_first=sparse_first-len(common_cold)
order=sorted(set(range(256))-sparse_ids-common_cold)+sorted(common_cold)+sorted(narrow_ids)+sorted(wide_ids)+sorted(hot_ids-set(range(256)))+sorted(set(range(len(unique)))-hot_ids)
remap={old:new for new,old in enumerate(order)}
unique=[unique[old]for old in order]
flash_patterns=len(hot_ids)
mapping=[remap[v]for v in mapping];player_map=[remap[v]for v in player_map];hazard_map=[remap[v]for v in hazard_map]
assert max(mapping)<256 and max(player_map)<256
falls=sorted({hazard_map[t]for t in frames[41*30:42*30]if t})
assert falls==list(range(falls[0],falls[0]+len(falls)))
walk_patterns=[mapping[frames[f*30+y*5+x]]for f in range(3)for y in range(1,6)for x in range(2)]
assert max(walk_patterns)<21
# Defeated grippers have two columns on each of four rows; the last pair
# moves one tile toward the front. Keep the same native pattern indices.
walk_patterns += [mapping[frames[3*30+y*5+x]] for y in range(1,5)
                  for x in ((1,2) if y<4 else (0,1))]
assert max(walk_patterns)<29
# Count actual ink-bearing destination cells, including each fine-X phase.
# A conservative 3x5 rectangle used to reject a walker that still fitted.
walk_costs=[];walk_coverage=[]
for frame in range(3):
    for phase in range(8):
        for face in range(2):
            cost=0;coverage=0
            for row in range(5):
                occupied=set()
                for y in range(8):
                    pixels=[]
                    for column in range(2):
                        pattern=unique[walk_patterns[frame*10+row*2+column]]
                        for byte in pattern[y*2:y*2+2]:pixels.extend((byte>>shift)&3 for shift in (6,4,2,0))
                    if face:pixels.reverse()
                    occupied.update((x+phase)//8 for x,pixel in enumerate(pixels) if pixel)
                cost+=len(occupied);coverage|=sum(1<<x for x in occupied)<<(row*3)
            walk_costs.append(cost);walk_coverage.append(coverage)
hot_falls=[]
hot=unique[:29]+[unique[i]for i in hot_falls]
mirrored=[v for p in hot for a,b in zip(p[::2],p[1::2])for v in (sum(((b>>(j*2))&3)<<(6-j*2)for j in range(4)),sum(((a>>(j*2))&3)<<(6-j*2)for j in range(4)))]
mask_records=[];mask_offsets=[]
anchors=array('gripperAnchorX',text)
for f in range(len(frames)//30):
    rows=tuple(sum(bool(frames[f*30+y*5+x])<<x for x in range(5))for y in range(6))
    assert max(rows)<16 or (f==15 and rows[5]==28 and max(rows[:5])<16)
    rows=tuple(r&15 for r in rows)
    record=(rows,anchors[f])
    if record not in mask_records:mask_records.append(record)
    mask_offsets.append(mask_records.index(record))
row_masks=[value for r,anchor in mask_records for value in [r[0]|(r[1]<<4),r[2]|(r[3]<<4),r[4]|(r[5]<<4),anchor]]
# Keep common actors in flash. The cold wizard/fire/MrX/
# death effects) retain exact pixels in the embedded SPI bank; nothing is dropped.
(out/'sparse-patterns.bin').write_bytes(bytes(v for pattern in unique[sparse_first:256]for v in pattern))
(out/'cold-patterns.bin').write_bytes(bytes(v for pattern in (unique[flash_patterns:]+unique[common_first:sparse_first])for v in pattern))
with (out/'palette.inc').open('a') as f:
    anchors=array('gripperAnchorX',text);counts=array('gripperTileCounts',text)
    assert all(a%4==0 and a//4<16 and n<16 for a,n in zip(anchors,counts))
    f.write('const uint8_t KfuMaskOffsets[] PROGMEM={'+','.join(map(str,mask_offsets))+'};\n')
    # This16-byte LUT fills otherwise wasted pre-bank alignment space
    # when emitted after the32-byte-aligned bitmap banks.
    f.write('const uint8_t KfuReverseNibble[] __attribute__((section(".text.kfu4_tail")))={'+','.join(str(int(f'{v:04b}'[::-1],2))for v in range(16))+'};\n')
    f.write('const uint8_t KfuEnemyRowMasks[] PROGMEM={'+','.join(map(str,row_masks))+'};\n')
    f.write('#define KFU_HOT_MIRROR_COUNT 29\n')
    f.write('#define KFU_FALL_MIRROR_FIRST '+str(falls[0])+'\n#define KFU_FALL_MIRROR_COUNT '+str(len(hot_falls))+'\n')
    f.write('#define KFU_COLD_PATTERN_FIRST '+str(flash_patterns)+'\n')
    f.write('#define KFU_SPARSE_PATTERN_FIRST '+str(sparse_first)+'\n#define KFU_SPARSE_PATTERN_COUNT '+str(len(sparse_ids))+'\n')
    f.write('#define KFU_COMMON_COLD_FIRST '+str(common_first)+'\n#define KFU_COMMON_COLD_COUNT '+str(len(common_cold))+'\n#define KFU_COMMON_COLD_INDEX '+str(len(unique)-flash_patterns)+'\n')
    f.write('#define KFU_SPARSE_NARROW_COUNT '+str(len(narrow_ids))+'\n')
    f.write('#define KFU_ENEMY_PATTERN_COUNT '+str(len(unique))+'\n')
    sparse=[]
    for index,pattern in enumerate(unique[sparse_first:256]):
        mask=sum(bool(b)<<i for i,b in enumerate(pattern));ink=[b for b in pattern if b]
        capacity=8 if index<len(narrow_ids)else 10
        assert len(ink)<=capacity
        sparse += [mask&255,mask>>8]+ink+[0]*(capacity-len(ink))
        restored=[];cursor=0
        for i in range(16):
            restored.append(ink[cursor]if mask>>i&1 else 0);cursor+=bool(mask>>i&1)
        assert tuple(restored)==pattern
    raw=unique[:common_first]+unique[256:flash_patterns]
    for kind,name,values in [('uint16_t','KfuWalkCoverage',walk_coverage),('uint8_t','KfuWalkCosts',walk_costs[:48]),('uint8_t','KfuWalkPatterns',walk_patterns),('uint8_t','KfuEnemyPatternMap',mapping),('uint8_t','KfuPlayerPatternMap',player_map),('uint8_t','KfuHazardPatternMap',[v&255 for v in hazard_map]),('uint8_t','KfuHazardPatternHigh',[sum(((hazard_map[i+j]>>8)&1)<<j for j in range(min(8,len(hazard_map)-i)))for i in range(0,len(hazard_map),8)]),('uint8_t','KfuEnemyWalkMirrors',mirrored),('uint8_t','KfuSparsePatterns',sparse),('uint8_t','KfuEnemyInterleaved',[v for pattern in raw for v in pattern])]:
        f.write('const '+kind+' '+name+'[] PROGMEM={'+','.join(map(str,values))+'};\n')
