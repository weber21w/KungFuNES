"""Native C547 point codes for the port's actor-kind order and six attack classes."""
KINDS=(0,2,3,9,4,16,15,12,13,14,1,5,6,10,17,8,7)
def score_indices(prg):
 def byte(a):return prg[a-0x8000]
 result=[]
 for port,kind in enumerate(KINDS):
  ptr=byte(0xbccb+kind)|(byte(0xbcdd+kind)<<8)
  result.extend(255 if port in (3,15) else byte(ptr+attack)for attack in range(6))
 return bytes(result)
def score_values(prg):
 return bytes(prg[0xbd45-0x8000+prg[0xbd2b-0x8000+i]]for i in range(29))
def score_codes(prg,bonus=0):
 indices=score_indices(prg);values=score_values(prg)
 return bytes(0 if i==255 else values[i+bonus]for i in indices)

if __name__=='__main__':
 from pathlib import Path
 from extract_nes import read_rom
 root=Path(__file__).resolve().parents[1]
 _,prg,_,_=read_rom(root/'data/resources/Kung Fu (Japan, USA).nes')
 (root/'data/score.inc').write_text('/* Native C547 base indices and BD2B/BD45 values, including bonuses. */\n'+
  'static const uint8_t scoreIndices[] PROGMEM={'+','.join(map(str,score_indices(prg)))+'};\n'+
  'static const uint8_t scoreValues[] PROGMEM={'+','.join(map(str,score_values(prg)))+'};\n')
