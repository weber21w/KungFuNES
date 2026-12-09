"""Decode generated ROM banks for AVR pointer inspection, independently of scanout."""
import re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def values(name,text):
 body=re.search(r'\b'+name+r'\[\].*?=\s*\{(.*?)\}',text,re.S)[1]
 return [int(v,0)for v in re.findall(r'0x[0-9a-fA-F]+|\b\d+\b',body)]
def packed_bank(name):
 files={'stageTiles':'stage-hud','playerBgTiles':'player-background','titleTiles':'title','clearTiles':'clear'}
 palette=values('KfuPalette',(ROOT/'.build/4bpp-game/palette.inc').read_text())
 if name=='stageTiles':
  pages=(ROOT/'.build/4bpp-game/palette.inc').read_text();extra=values('KfuExtraPairs',pages);ranges=values('KfuExtraPages',pages)
  palette+=extra[ranges[0]:ranges[0]+ranges[1]*2]
 codes=values(name,(ROOT/f'.build/4bpp-game/{files[name]}.inc').read_text())
 return [color for code in codes for color in palette[code:code+2]]
