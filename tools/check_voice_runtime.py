"""Compiled mixer timing checks adapted from Zelda3/tools/check_audio.py."""
import os,re,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def timing():
    directory=Path(os.environ.get('AVR_BIN',r'C:\Program Files (x86)\Atmel\Studio\7.0\toolchain\avr8\avr8-gnu-toolchain\bin'))
    tool=directory/'avr-objdump.exe' if (directory/'avr-objdump.exe').exists() else 'avr-objdump'
    dump=subprocess.check_output([str(tool),'-dz',str(ROOT/'.build/KungFu.elf')],text=True)
    labels={name:int(addr,16) for addr,name in re.findall(r'^([0-9a-f]+) <([^>]+)>:',dump,re.M)}
    instructions={}
    for line in dump.splitlines():
        match=re.match(r'^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2}\s+)+)\s*([a-z]+)\s*(.*)$',line)
        if not match: continue
        addr,raw,op,arg=match.groups()
        instructions[int(addr,16)]=(len(raw.split()),op,arg)
    def walk(pc,cycles=0,edges=(),spi=(),pcm=None,cs=(),reads=()):
        size,op,arg=instructions[pc];nxt=pc+size
        if op=='ret': return {(cycles+4,edges,spi,cs,reads)}
        if op=='sbi' and arg.startswith('0x05, 0'): edges+= (cycles,)
        if op in ('sbi','cbi') and arg.startswith('0x02, 4'):
            cs+=((cycles,1 if op=='sbi' else 0),)
        if op=='out' and arg.startswith('0x2e,'): spi+= (cycles,)
        if op=='in' and re.match(r'r\d+, 0x2e\b',arg): reads+=(cycles,)
        if op=='eor' and arg.startswith('r21, r21'):pcm=0
        if op=='rjmp':
            target=int(re.search(r';\s*0x([0-9a-f]+)',arg).group(1),16)
            return walk(target,cycles+2,edges,spi,pcm,cs,reads)
        if op.startswith('br'):
            target=int(re.search(r';\s*0x([0-9a-f]+)',arg).group(1),16)
            # TST r21 assembles as AND r21,r21; retain the sampler mode.
            previous=instructions.get(pc-2)
            if op=='breq' and pcm is not None and previous and previous[1:]==('and','r21, r21'):
                return walk(target if pcm==0 else nxt,cycles+(2 if pcm==0 else 1),edges,spi,pcm,cs,reads)
            return walk(target,cycles+2,edges,spi,pcm,cs,reads)|walk(nxt,cycles+1,edges,spi,pcm,cs,reads)
        if op in ('sbrc','sbrs','sbic','sbis'):
            next_size=instructions[nxt][0]
            if arg.startswith('r21, 0'):
                result=set()
                for bit in (0,1) if pcm is None else (pcm,):
                    skip=bit==(0 if op=='sbrc' else 1)
                    result |= walk(nxt+next_size if skip else nxt,
                                   cycles+1+next_size//2 if skip else cycles+1,
                                   edges,spi,bit,cs,reads)
                return result
            return walk(nxt,cycles+1,edges,spi,pcm,cs,reads)|walk(nxt+next_size,cycles+1+next_size//2,edges,spi,pcm,cs,reads)
        cost=2 if op in ('lds','sts','ld','ldd','st','std','push','pop','sbi','cbi','adiw','sbiw') else 1
        return walk(nxt,cycles+cost,edges,spi,pcm,cs,reads)
    normal=walk(labels['update_sound'])
    assert {(n,e) for n,e,*_ in normal}=={(261,(61,)),(261,()),(217,(128,))},normal
    fused=walk(labels['update_sound_spi']) if 'update_sound_spi' in labels else set()
    if fused:assert {(n,e) for n,e,*_ in fused}=={(338,(127,))},fused
    for paths,visible in ((normal,False),(fused,True)):
        for _,edges,spi,cs,reads in paths:
            active=bool(reads)
            assert len(spi)==(5 if visible else 0)+(5 if active else 0),spi
            assert all(b-a>=17 for a,b in zip(spi,spi[1:])),spi
            assert tuple(value for _,value in cs)==((0,1) if active else ())+((0,) if visible else ()),cs
            for read in reads:
                assert read-spi[4]>=17,'PCM read before transfer completion'
                assert read<cs[1][0],'Sample CS closed before reading SPDR'
            if active and visible:
                assert cs[1][0]+2<=cs[2][0]<spi[5],'PCM must close before map READ'
    print('PASS compiled mixer: fixed 128-cycle HSYNC edge, 217/261 kernel totals; 61-cycle EQ edge; synthesis/PCM on every VSYNC path; PCM SPI spacing and completed sample reads'+('; 338-cycle fused path' if fused else ''))


if __name__=="__main__": timing()
