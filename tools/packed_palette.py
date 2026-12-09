"""Stable RGB332 pair codebook shared by gameplay and embedded ending assets."""
from build_player_background import array
SOURCES=[('title','titleTiles'),('stage-hud','stageTiles'),('player-background','playerBgTiles'),('clear','clearTiles')]
def actor_palettes(root):
 return array('gripperPalettes',(root/'data/grippers.inc').read_text())+array('playerPalette',(root/'data/player.inc').read_text())
def fixed_pairs(root):
 pairs={p for file,name in SOURCES for p in zip(array(name,(root/f'data/{file}.inc').read_text())[::2],array(name,(root/f'data/{file}.inc').read_text())[1::2])}
 palettes=actor_palettes(root);fixed=palettes[:8]+palettes[-4:]
 for i in range(0,len(fixed),4):pairs.update((a,b)for a in fixed[i+1:i+4]for b in fixed[i+1:i+4])
 # Only universal actors reserve blue edges in every scene. Staff, Giant,
 # snake and magic colors belong in their floor's prepared palette page.
 for a in set(palettes[:8]+palettes[-4:])-{40}:pairs.update(((a,217),(217,a)))
 pairs.update((a,b)for a in (0,103,131,227,246)for b in (0,103,131,227,246))
 return sorted(pairs)

# Shared ROM tile order for gameplay and embedded native sequences.
PACKED_STAGE_OMIT=frozenset((2,73,74,75))
def packed_stage_indices(count):
 # The final ten digit tiles duplicate126..135 exactly.
 return [i for i in range(count) if i not in PACKED_STAGE_OMIT and not 136<=i<146]
