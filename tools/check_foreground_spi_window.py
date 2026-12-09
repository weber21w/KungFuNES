"""Count linked SPI transfers and foreground setup against enabled-IRQ windows.

This is an instruction trace of the linked, bounded transfer, not a live replay
patch. TCNT is sampled before OCR1A, so an interval rollover cannot validate a
late old-period counter. The mixer/raster timing has its independent check.
"""
from pathlib import Path
import re,subprocess,json
ROOT=Path(__file__).resolve().parents[1]
dump=subprocess.check_output(['avr-objdump','-dz',str(ROOT/'.build/KungFu.elf')],text=True)
labels={name:int(addr,16) for addr,name in re.findall(r'^([0-9a-f]+) <([^>]+)>:',dump,re.M)}
ins={}
for line in dump.splitlines():
 m=re.match(r'^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2}\s+)+)\s*([a-z]+)\s*(.*)$',line)
 if m:ins[int(m[1],16)]=(len(m[2].split()),m[3],m[4])
def trace(count,name="SpiRamReadInto"):
 regs=[0]*32;regs[18]=count;regs[24]=1;pc=labels[name];stack=[];cycles=0;carry=zero=0;closed=None
 for _ in range(10000):
  size,op,arg=ins[pc];nxt=pc+size;args=arg.split(';')[0].strip().split(', ');cost=1
  if op=='ldi':regs[int(args[0][1:])]=int(args[1],0)
  elif op=='dec':
   r=int(args[0][1:]);regs[r]=(regs[r]-1)&255;zero=regs[r]==0
  elif op in ('subi','sbci'):
   r=int(args[0][1:]);v=regs[r]-int(args[1],0)-(carry if op=='sbci' else 0);regs[r]=v&255;carry=v<0;zero=(v&255)==0 and (zero if op=='sbci' else True)
  elif op=='movw':
   a,b=[int(v[1:]) for v in args];regs[a:a+2]=regs[b:b+2]
  elif op in ('rcall','call','rjmp','breq','brne'):
   target=int(re.search(r';\s*0x([0-9a-f]+)',arg)[1],16)
   if op in ('rcall','call'):stack.append(nxt);nxt=target;cost=3 if op=='rcall' else 4
   elif op=='rjmp':nxt=target;cost=2
   elif zero==(op=='breq'):nxt=target;cost=2
  elif op=='ret':
   cycles+=4
   if not stack:return cycles,closed
   pc=stack.pop();continue
  elif op in ('cbi','sbi','st','ld'):cost=2
  elif op=='lpm':cost=3
  elif op not in ('out','in','nop'):raise AssertionError((hex(pc),op,arg))
  if op=='sbi' and arg.startswith('0x02, 4'):closed=cycles+2
  cycles+=cost;pc=nxt
 raise AssertionError('Unbounded SPI loop')
spi,cs_close=trace(17)
# Max cycle suffix from low TCNT sample through the successful guard return.
# Enumerate the linked guard paths; reject loops and retain complete paths.
def paths(pc,seen=frozenset(),cycles=0):
 if pc in seen:return []
 size,op,arg=ins[pc];nxt=pc+size;seen=seen|{pc}
 if op=='ret':return [cycles+4]
 cost=2 if op in ('lds','sts','ld','st') else 1
 if op.startswith('br'):
  target=int(re.search(r';\s*0x([0-9a-f]+)',arg)[1],16)
  return paths(nxt,seen,cycles+1)+paths(target,seen,cycles+2)
 if op=='rjmp':return paths(int(re.search(r';\s*0x([0-9a-f]+)',arg)[1],16),seen,cycles+2)
 return paths(nxt,seen,cycles+cost)
guard=max(paths(labels['VoiceSyncWindow']))
start=labels['ActorReadFrame'];end=next(addr for name,addr in labels.items()if addr>start and name!='ActorReadFrame')
setups=[]
for pc,(size,op,arg)in sorted(ins.items()):
 if not(start<=pc<end)or op not in ('call','rcall')or '<VoiceSyncWindow>'not in arg:continue
 cursor=pc+size;cycles=0
 while True:
  width,code,operand=ins[cursor]
  if code in ('call','rcall','jmp'):
   assert '<SpiRamReadInto>'in operand,(hex(cursor),operand)
   cycles+=4 if code=='call'else 3;break
  assert code in ('movw','subi','sbci','ldi'),(hex(cursor),code)
  cycles+=1;cursor+=width
 setups.append(cycles)
assert len(setups)==2,setups
bounded=guard+max(setups)+spi
assert 447+bounded<910,(guard,setups,spi,bounded)
assert 1279+bounded<1820
# Execute the two linked guard entry points for every possible timer value.
# Constant IO samples model one attempt; reaching the next sample is a retry.
def guard_attempt(entry,clock,period):
 regs=[(i*37+11)&255 for i in range(32)];regs[1]=0;before=regs.copy()
 pc=labels[entry];cycles=0;sample=None;seen_samples=0;carry=zero=0
 for _ in range(100):
  size,op,arg=ins[pc];nxt=pc+size;args=arg.split(';')[0].strip().split(', ');cost=1
  if op=='ldi':regs[int(args[0][1:])]=int(args[1],0)
  elif op=='lds':
   r=int(args[0][1:]);address=int(args[1],0);cost=2
   if address==0x84:
    seen_samples+=1
    if seen_samples>1:return None
    sample=cycles;regs[r]=clock&255
   elif address==0x85:regs[r]=clock>>8
   elif address==0x88:regs[r]=period&255
   elif address==0x89:regs[r]=period>>8
   else:raise AssertionError((entry,hex(pc),arg))
  elif op in ('cpi','cp','cpc','sbci'):
   r=int(args[0][1:]);operand=regs[int(args[1][1:])]if args[1].startswith('r')else int(args[1],0)
   value=regs[r]-operand-(carry if op in ('cpc','sbci')else 0);previous_zero=zero;carry=value<0;zero=(value&255)==0 and (previous_zero if op in ('cpc','sbci')else True)
   if op=='sbci':regs[r]=value&255
  elif op.startswith('br'):
   target=int(re.search(r';\s*0x([0-9a-f]+)',arg)[1],16)
   take={'breq':zero,'brne':not zero,'brcs':carry,'brlo':carry,'brcc':not carry,'brsh':not carry}[op]
   if take:nxt=target;cost=2
  elif op=='rjmp':nxt=int(re.search(r';\s*0x([0-9a-f]+)',arg)[1],16);cost=2
  elif op=='ret':
   assert sample is not None
   assert regs[1]==0 and regs[2:18]==before[2:18] and regs[20:24]==before[20:24]
   return cycles+4-sample
  else:raise AssertionError((entry,hex(pc),op,arg))
  cycles+=cost;pc=nxt
 raise AssertionError('Guard attempt did not return or retry')
limits={};admitted={};guard_cases=0
for entry,short_end in [('VoiceSyncWindow',448),('KfuScoreSyncWindow',400)]:
 samples=[];accepted=0
 for period in (909,1819):
  for clock in range(1820):
   suffix=guard_attempt(entry,clock,period)
   expected=384<=clock<(1280 if period==1819 else short_end)
   assert (suffix is not None)==expected,(entry,clock,period,suffix,expected)
   if suffix is not None:samples.append(suffix);accepted+=1
   guard_cases+=1
 limits[entry]=max(samples);admitted[entry]=accepted
# ScoreIO preserves its write argument across the private guard, then TST's Z
# survives the three LDI parameter loads before selecting the SPI tail jump.
def score_setup(write):
 regs=[0]*32;regs[24]=0x34;regs[25]=0x0c;regs[22]=write;pc=labels['ScoreIO'];zero=0;cycles=None
 for _ in range(50):
  size,op,arg=ins[pc];nxt=pc+size;args=arg.split(';')[0].strip().split(', ');cost=1
  if op=='movw':
   a,b=[int(v[1:])for v in args];regs[a:a+2]=regs[b:b+2]
  elif op=='ldi':regs[int(args[0][1:])]=int(args[1],0)
  elif op=='eor':
   a,b=[int(v[1:])for v in args];regs[a]^=regs[b];zero=regs[a]==0
  elif op=='and':
   a,b=[int(v[1:])for v in args];regs[a]&=regs[b];zero=regs[a]==0
  elif op in ('rcall','call'):
   assert '<KfuScoreSyncWindow>'in arg,arg
   assert cycles is None;cycles=0;pc=nxt;continue
  elif op=='breq':
   if zero:nxt=int(re.search(r';\s*0x([0-9a-f]+)',arg)[1],16);cost=2
  elif op in ('jmp','rjmp'):
   assert ('<SpiRamWriteFrom>'if write else '<SpiRamReadInto>')in arg,(write,arg)
   assert regs[18]+256*regs[19]==21 and regs[24]==1 and regs[20:22]==[0x34,0x0c]
   return cycles+(3 if op=='jmp'else 2)
  else:raise AssertionError((hex(pc),op,arg))
  if cycles is not None:cycles+=cost
  pc=nxt
 raise AssertionError('Score setup has no SPI tail')
score_read,score_read_cs=trace(21)
score_write,score_write_cs=trace(21,'SpiRamWriteFrom')
score_setups={str(v):score_setup(v)for v in (0,1,2,128,255)}
score_bound=limits['KfuScoreSyncWindow']+max(score_setups.values())+max(score_read,score_write)
assert 399+score_bound<910 and 1279+score_bound<1820,(limits,score_setups,score_bound)
# One-byte metadata readers share the preserved r22:r23 address across the
# same guard. Prove the naked entries, including eight-bit argument garbage
# in r25 and sixteen-bit rule-address carry/wrap, from linked instructions.
def byte_setup(entry,index,base):
 regs=[(i*29+7)&255 for i in range(32)];regs[1]=0;regs[24]=index&255
 regs[25]=index>>8
 before=regs.copy();pc=labels[entry];carry=0;after_guard=False;cycles=0
 for _ in range(50):
  size,op,arg=ins[pc];nxt=pc+size;args=arg.split(';')[0].strip().split(', ');cost=1
  if op=='mov':regs[int(args[0][1:])]=regs[int(args[1][1:])]
  elif op=='movw':
   a,b=[int(v[1:])for v in args];regs[a:a+2]=regs[b:b+2]
  elif op=='ldi':regs[int(args[0][1:])]=int(args[1],0)
  elif op=='eor':
   a,b=[int(v[1:])for v in args];regs[a]^=regs[b]
  elif op in ('subi','sbci'):
   r=int(args[0][1:]);value=regs[r]-int(args[1],0)-(carry if op=='sbci'else 0);carry=value<0;regs[r]=value&255
  elif op in ('rcall','call'):
   assert '<VoiceSyncWindow>'in arg
   assert not after_guard;after_guard=True;cycles=0
   for r in (18,19,24,25,26,27):regs[r]=199
   pc=nxt;continue
  elif op in ('rjmp','jmp'):
   target=int(re.search(r';\s*0x([0-9a-f]+)',arg)[1],16)
   if target==labels['SpiRamReadU8']:
    assert after_guard and regs[24]==1 and (regs[22]+256*regs[23])==((base+index)&65535),(entry,index,regs[22:24],base)
    assert regs[1]==0 and regs[2:18]==before[2:18]
    return cycles+(3 if op=='jmp'else 2)
   nxt=target;cost=3 if op=='jmp'else 2
  else:raise AssertionError((entry,hex(pc),op,arg))
  if after_guard:cycles+=cost
  pc=nxt
 raise AssertionError('Byte reader has no SPI tail')
manifest=json.loads((ROOT/'.build/voice-bank/manifest.json').read_text());byte_cases=0;byte_setups=[]
for entry,section,indices in [('ReadGroupByte','groups',range(65536)),('ReadRuleByte','rules',range(65536))]:
 base=next(v['offset']for v in manifest['actor_sections']if v['name']==section)&65535
 for index in indices:byte_setups.append(byte_setup(entry,index,base));byte_cases+=1
byte_spi,byte_cs=trace(0,'SpiRamReadU8');byte_bound=limits['VoiceSyncWindow']+max(byte_setups)+byte_spi
assert 447+byte_bound<910 and 1279+byte_bound<1820
# Moth/cold entries share the existing guard but have distinct post-guard
# setup. Execute their linked setup and bound the complete transfer separately.
def asset_setup(entry,index,write,base,count):
 regs=[(i*31+5)&255 for i in range(32)];regs[1]=0
 pointer=0x0b34
 if entry=='TurnIO':regs[24]=pointer&255;regs[25]=pointer>>8;regs[22]=write
 elif entry=='MothIO':regs[24]=pointer&255;regs[25]=pointer>>8;regs[22]=index;regs[20]=write
 elif entry=='SceneRead16':regs[24]=index&255;regs[25]=index>>8;regs[22]=pointer&255;regs[23]=pointer>>8
 else:regs[24]=index;regs[22]=pointer&255;regs[23]=pointer>>8
 before=regs.copy();pc=labels[entry];carry=zero=0;cycles=None
 for _ in range(80):
  size,op,arg=ins[pc];nxt=pc+size;args=arg.split(';')[0].strip().split(', ');cost=1
  if op=='mov':regs[int(args[0][1:])]=regs[int(args[1][1:])]
  elif op=='movw':
   a,b=[int(v[1:])for v in args];regs[a:a+2]=regs[b:b+2]
  elif op=='ldi':regs[int(args[0][1:])]=int(args[1],0)
  elif op in ('eor','and','add','adc'):
   a,b=[int(v[1:])for v in args];old=regs[a]
   value=old^regs[b]if op=='eor'else old&regs[b]if op=='and'else old+regs[b]+(carry if op=='adc'else 0)
   regs[a]=value&255;zero=regs[a]==0
   if op in ('add','adc'):carry=value>255
  elif op=='mul':
   a,b=[int(v[1:])for v in args];v=regs[a]*regs[b];regs[0]=v&255;regs[1]=v>>8;carry=bool(v&32768);zero=v==0;cost=2
  elif op in ('subi','sbci'):
   r=int(args[0][1:]);v=regs[r]-int(args[1],0)-(carry if op=='sbci'else 0);regs[r]=v&255;carry=v<0;zero=regs[r]==0
  elif op in ('rcall','call'):
   assert '<VoiceSyncWindow>'in arg and cycles is None
   for r in (18,19,24,25,26,27):regs[r]=199
   cycles=0;pc=nxt;continue
  elif op=='breq':
   if zero:nxt=int(re.search(r';\s*0x([0-9a-f]+)',arg)[1],16);cost=2
  elif op in ('jmp','rjmp'):
   target=int(re.search(r';\s*0x([0-9a-f]+)',arg)[1],16);cost=3 if op=='jmp'else 2
   if target in (labels['SpiRamReadInto'],labels['SpiRamWriteFrom']):
    assert target==labels['SpiRamWriteFrom'if write else'SpiRamReadInto']
    assert regs[24]==1 and regs[18]+256*regs[19]==count
    assert regs[20]+256*regs[21]==pointer
    assert regs[22]+256*regs[23]==(index if entry=='SceneRead16'else base+index*(6 if entry=='MothIO'else 16))&65535
    assert regs[1]==0 and regs[2:18]==before[2:18]
    return cycles+cost
   nxt=target
  else:raise AssertionError((entry,hex(pc),op,arg))
  if cycles is not None:cycles+=cost
  pc=nxt
 raise AssertionError('No asset transfer tail')
asset_proofs={}
for entry,section,indices,count,writes in [('TurnIO','inactive_player',range(1),16,(0,1,128,255)),('SparsePatternRead','sparse_patterns',range(83),16,(0,)),('MothIO','moth_state',range(9),6,(0,1,128,255)),('ColdPatternRead','cold_patterns',range(next(v['bytes']//16 for v in manifest['actor_sections']if v['name']=='cold_patterns')),16,(0,))]:
 base=next(v['offset']for v in manifest['actor_sections']if v['name']==section)&65535
 asset_setups=[asset_setup(entry,i,w,base,count)for i in indices for w in writes]
 read_cycles,_=trace(count);write_cycles,_=trace(count,'SpiRamWriteFrom')
 bound=limits['VoiceSyncWindow']+max(asset_setups)+max(read_cycles,write_cycles if len(writes)>1 else 0)
 assert 447+bound<910 and 1279+bound<1820,(entry,bound)
 asset_proofs[entry]=dict(cases=len(asset_setups),setup=max(asset_setups),transfer=max(read_cycles,write_cycles if len(writes)>1 else 0),total_bound=bound,short_margin=910-447-bound,normal_margin=1820-1279-bound)

# Scene cache uses an arbitrary full16-bit source address and the same16-byte
# burst, preserving pointer/address across the guard without a stack frame.
scene_setups=[asset_setup('SceneRead16',i,0,0,16)for i in range(65536)]
scene_spi,_=trace(16);scene_bound=limits['VoiceSyncWindow']+max(scene_setups)+scene_spi
assert 447+scene_bound<910 and 1279+scene_bound<1820
asset_proofs['SceneRead16']=dict(cases=65536,setup=max(scene_setups),transfer=scene_spi,total_bound=scene_bound,short_margin=910-447-scene_bound,normal_margin=1820-1279-scene_bound)

report=dict(spi17_cycles_including_ret=spi,cs_closed_after_cycles=cs_close,guard_suffix_bound=guard,caller_setup_cycles=setups,total_bound=bounded,short_interval_minimum_margin=910-447-bounded,normal_interval_minimum_margin=1820-1279-bounded,interrupts_enabled=True,guard_admission_cases=guard_cases,guard_suffixes=limits,score_read21_cycles=score_read,score_write21_cycles=score_write,score_read_cs_closed=score_read_cs,score_write_cs_closed=score_write_cs,score_setup_cycles=score_setups,score_total_bound=score_bound,score_short_margin=910-399-score_bound,score_normal_margin=1820-1279-score_bound)
report.update(asset_transfers=asset_proofs)
report.update(byte_reader_address_cases=byte_cases,byte_reader_setup_cycles=max(byte_setups),byte_read_cycles=byte_spi,byte_read_cs_closed=byte_cs,byte_total_bound=byte_bound,byte_short_margin=910-447-byte_bound,byte_normal_margin=1820-1279-byte_bound)
(ROOT/'.build/foreground-spi-window-check.json').write_text(json.dumps(report,indent=2)+'\n')
print('PASS linked foreground SPI windows:',report)
