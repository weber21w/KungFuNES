"""Pack rescue and ending tile timelines into the concatenated SPI payload."""
import json
from pathlib import Path
from packed_palette import fixed_pairs,packed_stage_indices
from build_player_background import array
from nes_scene_reference import scene_timeline

ROOT=Path(__file__).resolve().parents[1]

def build(name="ending",shared_maps=False):
 fields=list(scene_timeline(name))
 total_fields=sum(hold for _,hold,*_ in fields)
 used_tiles={tile for cells,*_ in fields for tile in cells}
 pairs=fixed_pairs(ROOT)
 extra={pair for tile in used_tiles for pair in zip(tile[::2],tile[1::2])}-set(pairs)
 pairs+=sorted(extra);assert len(pairs)<=128;codes={p:i*2 for i,p in enumerate(pairs)}
 palette=bytes(c for pair in pairs for c in pair)+bytes(256-len(pairs)*2)
 raw=array('stageTiles',(ROOT/'data/stage-hud.inc').read_text());rom={bytes(raw[old*64:old*64+64]):new+54 for new,old in enumerate(packed_stage_indices(len(raw)//64))}
 assert max(rom.values())<224
 all_tiles=sorted(used_tiles-rom.keys())
 assert len(all_tiles)<256;dictionary={tile:i for i,tile in enumerate(all_tiles)}
 stream=bytearray(palette+bytes([len(all_tiles)]))
 for tile in all_tiles:stream.extend(bytes(codes[p]for p in zip(tile[::2],tile[1::2])))
 cache={};peak=0;events=[];maps={}
 for tiles,hold,frame,cue,tally in fields:
  wanted=set(tiles)-rom.keys();peak=max(peak,len(wanted));assert len(wanted)<=54
  cache={tile:slot for tile,slot in cache.items()if tile in wanted};free=iter(sorted(set(range(54))-set(cache.values())));loads=[]
  for tile in sorted(wanted-cache.keys()):
   slot=next(free);cache[tile]=slot;loads.append(bytes([slot,dictionary[tile]]))
  # Scene renderer stages two bytes per load in the retired HUD map.
  assert len(loads)*2<=108
  cells=[rom[tile]if tile in rom else cache[tile]for tile in tiles]
  packed=[];i=0
  while i<len(cells):
   length=0;distance=0
   for back in range(1,min(i,255)+1):
    n=0
    while n<34 and i+n<len(cells) and cells[i+n]==cells[i+n-back]:n+=1
    if n>length:length,distance=n,back
   if length>=3:packed.extend((221+length,distance));i+=length
   else:packed.append(cells[i]);i+=1
  check=[];i=0
  while i<len(packed):
   token=packed[i];i+=1
   if token<224:check.append(token)
   else:
    back=packed[i];i+=1
    for _ in range(token-221):check.append(check[-back])
  assert check==cells
  wait=65535 if tally else int(hold)
  events.append(dict(scene_field=frame,fields=hold,tally=tally,pause_allowed=True,tiles=len(loads),map_bytes=len(packed),music=(cue&63)if name=='ending'else 0,sample=(cue&63)if name!='ending'else 0,rng_reset=bool(cue&64),offset=len(stream)))
  key=bytes(packed);back=maps.get(key) if shared_maps else None
  stream.extend(wait.to_bytes(2,'little')+bytes([cue|(128 if back is not None else 0),len(loads)]));stream.extend(b''.join(loads))
  if back is not None:stream.extend(back.to_bytes(2,'little'))
  else:maps[key]=len(stream);stream.extend(key)
 stream.extend(b'\0\0');assert total_fields==(1501 if name=="ending" else 500)
 out=ROOT/f'.build/{name}';out.mkdir(exist_ok=True)
 (out/f'{name}.bin').write_bytes(stream)
 (out/'manifest.json').write_text(json.dumps(dict(bytes=len(stream),fields=int(total_fields),events=events,ram_tile_peak=peak,pairs=len(pairs),dictionary_tiles=len(all_tiles),format='palette256, dictionary_count:u8, dictionary32; {hold:u16,cue:u8,loads:u8,{slot:u8,id:u8},mapLZ704}; token224..255 copies length token-221 from next-byte distance; hold0 terminates; hold65535 runs health/time tally and the first mode6 field'),indent=2)+'\n')
 print(f'{name}: {len(stream):,} SPI bytes, {len(events)} events/{total_fields} fields, {peak}/54 RAM tiles, {len(pairs)}/128 pairs')
 return bytes(stream)
if __name__=='__main__':build()
