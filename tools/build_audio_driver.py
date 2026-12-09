"""Extract note, envelope and sequence data for the native sound driver."""
import json,hashlib
from pathlib import Path
from nes_player_reference import reference_rom
ROOT=Path(__file__).resolve().parents[1]

def build():
    # reference_rom verifies this revision through the existing ROM extractor.
    rom,prg,_,_=reference_rom()
    assert hashlib.sha256(rom).hexdigest()=='ba57badd19db565481c5d9d7f86bfa0a919725a9661144d69925f501c9a0f4a1', 'Unsupported sound ROM revision' 
    manifest=json.loads((ROOT/'.build/voice-bank/manifest.json').read_text())
    mapping=[]
    for c in manifest['clips']:
        if not c['name'].startswith('dmc_'):continue
        _,address,length,_,rate=c['name'].split('_')
        mapping.append([(int(address,16)-0xc000)//64,(int(length)-1)//16,int(rate,16),c['id']])
    lines=['/* Generated native sequencer data from the verified Kung Fu ROM. */']
    sections=[('kfu_music_data',0xfce8,0x10000),('kfu_kick_noise',0xf883,0xf887),
              ('kfu_noise_data',0xf980,0xf9b9),('kfu_sample_data',0xfa35,0xfa8a)]
    total=0
    for name,start,end in sections:
        data=prg[start-0x8000:end-0x8000];total+=len(data)
        lines += [f'.section .progmem.data.{name},"a",@progbits',
                  f'.type {name}, @object', f'.size {name}, {len(data)}', f'{name}:']
        for i in range(0,len(data),16):
            lines.append('\t.byte '+','.join(map(str,data[i:i+16])))
    data=bytes(value for row in mapping for value in row)
    name='kfu_dmc_clips'
    lines += [f'.section .progmem.data.{name},"a",@progbits',
              f'.type {name}, @object', f'.size {name}, {len(data)}', f'{name}:']
    for i in range(0,len(data),16):
        lines.append('\t.byte '+','.join(map(str,data[i:i+16])))
    (ROOT/'.build/audio-driver.inc').write_text('\n'.join(lines)+'\n')
    print(f'Extracted {total} native note/envelope/sequence bytes and {len(mapping)} DMC variants; no sound-program opcodes.')
if __name__=='__main__':build()
