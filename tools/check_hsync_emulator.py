"""Measure physical SYNC GPIO edges, including raster/IRQ handoffs."""
import socket,json,subprocess,time,shutil,pathlib,collections,argparse,hashlib
ap=argparse.ArgumentParser();ap.add_argument("--emulator",required=True);ap.add_argument("--port",type=int,default=19483);ap.add_argument('--fields',type=int,default=1800);ap.add_argument('--from-reset',action='store_true');ap.add_argument('--out',type=pathlib.Path);ap.add_argument('--unattended',action='store_true');a=ap.parse_args()
root=pathlib.Path(__file__).resolve().parents[1]; out=(a.out or root/'.build/hsync-emulator').resolve();out.mkdir(parents=True,exist_ok=True)
shutil.copy2(root/'default/KungFu.uze',out/'KungFu.uze')
shutil.copy2(root/'.build/KungFu.elf',out/'KungFu.elf')
p=subprocess.Popen([str(pathlib.Path(a.emulator).resolve()),'--headless','--paused','--unthrottled','--api-port',str(a.port),'--config',str(out/'config.cfg'),str(out/'KungFu.uze')],cwd=out,stdout=open(out/'emu.log','w'),stderr=subprocess.STDOUT)
try:
 s=None
 for _ in range(100):
  try:s=socket.create_connection(('localhost',a.port));break
  except OSError:time.sleep(.05)
 if s is None:raise RuntimeError('Could not connect to the CUzeBox API')
 s.settimeout(40);f=s.makefile('rwb');f.readline()
 def cmd(c):
  f.write((c+'\n').encode());f.flush()
  while True:
   r=json.loads(f.readline())
   if 'event' not in r:break
  assert r.get('ok'),(c,r)
  return r
 def run(n):
  t=cmd('GET_FRAME')['frame']+n;cmd(f'RUN_FRAMES {n}');cmd(f'WAIT_FRAME {t}')
 # Default scope starts at main; --from-reset also records and rejects
 # anomalies during resident bootloader loading and kernel initialization.
 # Keep that failed reset audit instead of silently excluding its gaps.
 symbols={line.split()[-1]:int(line.split()[0],16) for line in subprocess.check_output(['avr-nm',str(out/'KungFu.elf')],text=True).splitlines() if len(line.split())==3}
 if not a.from_reset:
  cmd(f"RUN_TO {symbols['main']//2}")
  for _ in range(1000):
   status=cmd('RUN_STATUS')
   if status['paused'] and status['break_hit'] and status['break_addr']==symbols['main']//2:break
   time.sleep(.01)
  else:raise AssertionError('main was not reached')
  cmd('BREAK TEMP CLEAR')
 start_cycle=cmd('READ_REGS')['cycle']
 cmd('LOGIC_TRACE MASK 4');cmd('LOGIC_TRACE ENABLE')
 report={};previous=None;last_edge=None;bad=[];pulse_bad=[];bad_count=0;pulse_bad_count=0;spacing=collections.Counter();widths=collections.Counter();total=0
 # Read every ten fields: 5420 edges fit the 8192-event ring. Do not
 # silently discard old edges by sampling only the last fields of a run.
 for block in range((a.fields+9)//10):
  if not a.unattended:
   if block==120:cmd('SET_INPUT 0 8 3')
   if block==121:cmd('CLEAR_INPUT 0')
   if block==165:cmd('SET_INPUT 0 129 120')
  cmd('LOGIC_TRACE CLEAR');run(min(10,a.fields-block*10))
  st=cmd('LOGIC_TRACE STATUS');assert st['first_seq']==0,st
  ev=[];seq=0
  while True:
   r=cmd(f'LOGIC_TRACE READ {seq} 384');ev+=r['events'];seq=r['next_seq']
   if not r['count']:break
  for e in ev:
   if e['value']==0 and previous is not None:
    delta=(e['abs_cycle']-previous['abs_cycle'])&0xffffffff
    # Every game-owned interval is checked, including first scanout.
    spacing[delta]+=1;total+=1
    if delta not in (1820,910):
     bad_count+=1
     if len(bad)<32:bad.append({'before':previous,'after':e,'spacing':delta})
   if e['value']==0:previous=e
   if last_edge is not None and last_edge['value']==0 and e['value']==1:
    width=(e['abs_cycle']-last_edge['abs_cycle'])&0xffffffff;widths[width]+=1
    if width not in (136,68,774):
     pulse_bad_count+=1
     if len(pulse_bad)<32:pulse_bad.append({'fall':last_edge,'rise':e,'width':width})
   last_edge=e
 report={'firmware_sha256':hashlib.sha256((out/'KungFu.uze').read_bytes()).hexdigest(),'fields':a.fields,'intervals':total,'spacing':dict(spacing),'pulse_widths':dict(widths),'bad_intervals':bad,'bad_interval_count':bad_count,'bad_pulse_widths':pulse_bad,'bad_pulse_width_count':pulse_bad_count,'from_reset':a.from_reset,'capture_start_at_main_cycle':start_cycle,'scope':('reset including resident bootloader and kernel initialization' if a.from_reset else ('game main, assets and unattended attract' if a.unattended else 'game main, assets, title/attract/Start/gameplay'))+'; all falling-edge periods and low pulse widths, no RAM writes; 910-clock vertical half-lines expected'}
 report['emulator']=str(pathlib.Path(a.emulator).resolve())
 report['emulator_sha256']=hashlib.sha256(pathlib.Path(a.emulator).read_bytes()).hexdigest()
 (out/'report.json').write_text(json.dumps(report,indent=2));assert not bad_count and not pulse_bad_count,{'bad_intervals':bad_count,'bad_widths':pulse_bad_count,'spacing':dict(spacing),'widths':dict(widths),'report':str(out/'report.json')}
 print('PASS GPIO SYNC:',total,'intervals,',dict(spacing),'widths',dict(widths),'over',a.fields,'fields')
finally:
 try:cmd('QUIT')
 except: p.terminate()
 p.wait()
