"""Bake DMC voices at15,734 Hz and archive actor graphics in the shared SPI bank.
No runtime resampling; the generated bank is loaded from SD at startup.
"""
from pathlib import Path
import argparse, hashlib, json, struct, wave, binascii, re
import numpy as np
from nes_player_reference import JumpCPU, reference_rom

ROOT=Path(__file__).resolve().parents[1]
RATE=15734
FIELD_RATE=60.0988
CPU_HZ=1789773
PERIODS=(428,380,340,320,286,254,226,214,190,160,142,128,106,85,72,54)
ROM_SHA='ba57badd19db565481c5d9d7f86bfa0a919725a9661144d69925f501c9a0f4a1'

def events_for(request,prg):
    cpu=JumpCPU(prg); events=[]
    for frame in range(512):
        cpu.mem[0xfd]=request if frame==0 else 0
        cpu.mem[0x4015]=0
        cpu.run(0xfa8a)
        if cpu.mem[0x4015]==31:
            events.append(dict(frame=frame,rate=cpu.mem[0x4010]&15,
                address=0xc000+64*cpu.mem[0x4012],length=16*cpu.mem[0x4013]+1))
        if frame and not cpu.mem[0x7d9]:return events,frame
    raise ValueError('Voice sequence failed to finish')

def dmc(raw,level=0):
    out=[]
    for byte in raw:
        for bit in range(8):
            if byte&(1<<bit):
                if level<=125:level+=2
            elif level>=2:level-=2
            out.append(level)
    return np.asarray(out,dtype=np.float64)

def render(prg,events):
    # Piecewise-constant DAC waveform; retriggers interrupt the prior sample.
    times=[0.0];levels=[0.0]
    for index,e in enumerate(events):
        start=e['frame']/FIELD_RATE
        raw=prg[e['address']-0x8000:e['address']-0x8000+e['length']]
        if len(raw)!=e['length']:raise ValueError('DMC sample outside PRG')
        next_start=events[index+1]['frame']/FIELD_RATE if index+1<len(events) else float('inf')
        step=PERIODS[e['rate']]/CPU_HZ
        decoded=dmc(raw,int(levels[-1]))
        for j,value in enumerate(decoded):
            t=start+(j+1)*step
            if t>=next_start:break
            times.append(t);levels.append(float(value))
    end=times[-1]+1/RATE
    times.append(end);levels.append(levels[-1])
    times=np.asarray(times);levels=np.asarray(levels)
    integral=np.r_[0,np.cumsum(np.diff(times)*levels[:-1])]
    edges=np.arange(int(end*RATE)+1)/RATE
    area=np.interp(edges,times,integral)
    pcm=np.diff(area)*RATE
    pcm=np.clip(np.rint((pcm-pcm.mean())/2),-32,31).astype(np.int8)
    # Smooth the end back to zero so the target's held final DAC is neutral.
    tail=[];last=int(pcm[-1])
    while last:
        last+=-1 if last>0 else 1;tail.append(last)
    return np.r_[pcm,np.asarray(tail,dtype=np.int8)].astype(np.int8)

def encode(pcm):
    values=list(map(int,pcm));codes=[]
    if not values:raise ValueError('Empty clip')
    for a,b in zip(values,values[1:]):
        if not -7<=b-a<=7:raise ValueError('Delta exceeds Zelda3 nibble range')
        codes.append(b-a+8)
    codes.append(0)
    if len(codes)&1:codes.append(0)
    return values[0],bytes((a<<4)|b for a,b in zip(codes[::2],codes[1::2]))

def decode(first,stream):
    result=[first];level=first
    for byte in stream:
        for code in (byte>>4,byte&15):
            if not code:return np.asarray(result,dtype=np.int8)
            level+=code-8
            if not -32<=level<=31:raise ValueError('Decoded level outside mixer headroom')
            result.append(level)
    raise ValueError('Missing terminator')

def build(out):
    rom=ROOT/'data/resources/Kung Fu (Japan, USA).nes'
    if hashlib.sha256(rom.read_bytes()).hexdigest()!=ROM_SHA:raise ValueError('Unsupported ROM revision')
    _,prg,_,_=reference_rom()
    out.mkdir(parents=True,exist_ok=True)
    jobs=[];variants={};requests=[]
    # All direct and sequenced FD requests, including the three voice sequences.
    for request in (1,2,4,8,16,32,64,128):
        events,finish=events_for(request,prg)
        name=f'request_{request:02x}'
        jobs.append((name,events))
        requests.append(dict(request=request,clip=name,driver_end_frame=finish,events=events))
        for e in events:
            key=(e['address'],e['length'],e['rate'])
            variants[key]=dict(e,frame=0)
    for (address,length,rate),event in sorted(variants.items()):
        jobs.append((f'dmc_{address:04x}_{length}_rate_{rate:02x}',[event]))
    # Generic clip directory: u24 offset, signed first level. Same stream codec
    # as Zelda3, with bank-aware offsets instead of its eight-entry index.
    image=bytearray(len(jobs)*4);clips=[];stored={}
    for i,(name,events) in enumerate(jobs):
        pcm=render(prg,events);first,packed=encode(pcm)
        if not np.array_equal(decode(first,packed),pcm):raise ValueError('Codec round trip failed')
        key=(first,packed)
        if key in stored:offset=stored[key]
        else:
            if len(packed)>65536:raise ValueError('One clip exceeds an SPI bank')
            if len(image)%65536+len(packed)>65536:image.extend(bytes(65536-len(image)%65536))
            offset=len(image);stored[key]=offset;image.extend(packed)
        image[i*4:i*4+4]=offset.to_bytes(3,'little')+bytes([first&255])
        with wave.open(str(out/(name+'.wav')),'wb') as wav:
            wav.setnchannels(1);wav.setsampwidth(1);wav.setframerate(RATE)
            wav.writeframes((pcm.astype(np.int16)+128).astype(np.uint8).tobytes())
        clips.append(dict(id=i,name=name,offset=offset,first=first,bytes=len(packed),samples=len(pcm),seconds=len(pcm)/RATE))
    # Keep frequently rendered planar tiles outside program flash. The PCM
    # directory/streams remain unchanged; graphics begin in SPI bank one.
    audio_bytes=len(image)
    actor_base=(len(image)+15)&~15
    assert actor_base>=65536 # Foreground graphics helpers use SPI bank one.
    if len(image)>actor_base:raise ValueError('PCM bank overlaps actor storage')
    image.extend(bytes(actor_base-len(image)))
    sections=[]
    def append_section(name,source):
        sections.append(dict(name=name,offset=len(image),bytes=len(source),sha256=hashlib.sha256(source).hexdigest()))
        image.extend(source)
    for name,path in [('player','data/player.inc'),('enemies','data/grippers.inc')]:
        text=(ROOT/path).read_text()
        symbol='playerTiles2bpp' if name=='player' else 'gripperTiles2bpp'
        body=re.search(symbol+r'\[\] PROGMEM = \{(.*?)\};',text,re.S)[1]
        append_section(name,bytes(int(n) for n in re.findall(r'\b\d+\b',body)))
    # Preserve the complete original sprite CHR, actor records, palette selectors
    # and anchors for later floors. These are assets, not implemented enemy AI.
    from nes_sprite_reference import chr_data
    # Forward pair-grouped actor archive for the older audition path.
    # Production4bpp uses the flash dictionary; no mirrored SPI half is read.
    from build_player_background import array
    raw=array('hazardTiles2bpp',(ROOT/'data/grippers.inc').read_text());packed=[]
    for low,high in zip(raw[::2],raw[1::2]):
        pixels=[((low>>bit)&1)|(((high>>bit)&1)<<1) for bit in range(7,-1,-1)]
        packed.extend(sum(pixels[i+j]<<(6-j*2) for j in range(4)) for i in (0,4))
    # The production 4bpp renderer fetches both facings from flash. No runtime
    # caller reads a mirrored SPI half; keep only the archival forward tiles.
    append_section('hazards',b'') # Production reads these patterns from flash.
    # Scene readers embed bank-one addresses. Preserve the ending offset.
    append_section('reserved',bytes(88950-len(image)))
    from build_ending import build as build_ending
    append_section('ending',build_ending())
    append_section('rescue',build_ending('rescue3',True))
    from packed_palette import fixed_pairs
    pairs=fixed_pairs(ROOT);codes={p:2*i for i,p in enumerate(pairs)}
    raw=array('titleTiles',(ROOT/'data/title.inc').read_text())[:54*64]
    append_section('title',bytes(c for pair in pairs for c in pair)+bytes(256-len(pairs)*2)+bytes(codes[p]for p in zip(raw[::2],raw[1::2])))
    # Packed menus are loaded only while gameplay PCM is stopped.
    stage=(ROOT/'data/stage-hud.inc').read_text();menu=array('roundMenu',stage);pixels=[];at=0
    for _ in range(19):
        n=menu[at];pal=menu[at+1:at+1+n];at+=n+1;assert n==2
        for _ in range(8):
            value=menu[at];at+=1;pixels.extend(pal[(value>>bit)&1]for bit in range(7,-1,-1))
    append_section('round_menu',bytes(codes[p]for p in zip(pixels[::2],pixels[1::2])))
    raw=array('clearTiles',(ROOT/'data/clear.inc').read_text())
    append_section('clear_menu',bytes(codes[p]for p in zip(raw[::2],raw[1::2])))
    # Original group metadata is read infrequently and shares the preloaded
    # asset bank, preserving flash for native gameplay without extra SD files.
    groups=bytes(prg[0xa2f6-0x8000:0xa469-0x8000])+bytes(prg[0xa2b4-0x8000:0xa2d4-0x8000])
    sides=prg[0xa2d4-0x8000:0xa2ec-0x8000]
    groups+=bytes(sum((sides[i*8+j]&1)<<j for j in range(8))for i in range(3))
    assert len(groups)==406
    groups+=bytes(prg[0xa2a0-0x8000:0xa2b4-0x8000])
    groups+=bytes(prg[0xa170-0x8000:0xa180-0x8000])
    assert len(groups)==442
    append_section('groups',groups)
    text=(ROOT/'data/grippers.inc').read_text()
    body=re.search(r'gripperFrames\[\]\[30\] PROGMEM = \{(.*?)\};',text,re.S)[1]
    frames=bytes(int(n)for n in re.findall(r'\b\d+\b',body))
    anchors=array('gripperAnchorX',text);packed=[]
    for frame,anchor in enumerate(anchors):
        tile_ids=frames[frame*30:(frame+1)*30]
        rows=[sum(bool(tile_ids[y*5+x])<<x for x in range(5))&15 for y in range(6)]
        packed.extend(tile_ids);packed.extend([rows[0]|rows[1]<<4,rows[2]|rows[3]<<4,rows[4]|rows[5]<<4,anchor])
    player_frame_first=len(anchors)
    player_text=(ROOT/'data/player.inc').read_text()
    body=re.search(r'playerFrames\[\]\[30\] PROGMEM = \{(.*?)\};',player_text,re.S)[1]
    player_frames=list(map(int,re.findall(r'\b\d+\b',body)))
    assert len(player_frames)==600
    for at in range(0,len(player_frames),30):packed.extend(player_frames[at:at+30]+[0]*4)
    append_section('actor_frames',bytes(packed))
    # Cold boss choices are read only in foreground, never from HSYNC.
    def native_table(address, count):
        start=address-0x8000
        return prg[start:start+count]

    rules=(native_table(0xcf56,32)+native_table(0xceee,48)
           +native_table(0xce14,16)+native_table(0xce9e,16))
    assert len(rules)==112
    from score_reference import score_indices,score_values
    rules+=score_indices(prg)+score_values(prg)
    # Each native group column stores its enemy selector in bits 7:6.
    # Pack four selectors per byte, first column in the low bits.
    # Floor five includes the terminal column at $A468.
    for floor in range(1,5):
        columns=native_table(0xa2f6+74*floor,75 if floor==4 else 74)
        rules+=bytes(sum((column>>6)<<(2*slot)
                         for slot,column in enumerate(columns[start:start+4]))
                     for start in range(0,len(columns),4))
    assert len(rules)==319
    # Staff and Giant each have eight windup values in their own ROM table.
    rules+=native_table(0xce06,8)+native_table(0xce7a,8)+native_table(0x812a,20)
    assert len(rules)==355
    extra=list(map(int,re.search(r'KfuExtraPairs\[\].*?\{([^}]+)',(ROOT/'.build/4bpp-game/palette.inc').read_text())[1].split(',')))
    assert len(extra)<=256 and len(extra)%2==0
    # Preserve all established gameplay rule offsets. The old130-byte palette
    # reservation remains padding; the expanded palette follows the rules.
    rules+=bytes(130)+bytes({5:10,8:13,10:16,12:18,18:25,19:25}.get(i,0)for i in range(20))
    assert len(rules)==505
    # Native type IDs at $A189 precede the two placement tables.
    # Translate snake, dragon and confetti containers to the port's actor IDs.
    hazard_kind={0x0f:6,0x0d:8,0x0c:7}
    rules+=bytes(hazard_kind[kind] for kind in native_table(0xa189,16))
    rules+=native_table(0xa199,16)+native_table(0xa1a9,16)
    assert len(rules)==553
    rules+=native_table(0xce28,20)
    assert len(rules)==573
    rules+=bytes(prg[0xa1bc-0x8000:0xa1d1-0x8000])
    assert len(rules)==594
    # D192 full-slot pending-hit path retains ADDA's D118 low-byte scratch.
    rules+=bytes(prg[0xce9e-0x8000+24+band*4]for band in range(4))
    assert len(rules)==598
    rules+=bytes(prg[(0xce6e if giant else 0xcdfa)-0x8000+band*4]for giant in (False,True)for band in range(3))
    assert len(rules)==604
    rules+=bytes((prg[0xbb80-0x8000+band]<<4)|prg[0xbb8c-0x8000+band]for band in range(4))
    assert len(rules)==608
    rules+=bytes(extra)
    append_section('rules',rules)
    append_section('score_state',bytes(21))
    append_section('inactive_player',bytes(16))
    append_section('moth_state',bytes(30))
    append_section('knife_state',bytes(24))
    assert sections[-1]['name']=='knife_state' and sections[-1]['offset']==sections[-2]['offset']+30
    music=bytes(prg[0xfce8-0x8000:0x10000-0x8000])
    assert len(music)==792
    append_section('music_data',music)
    title_map=(ROOT/'data/title-map.inc').read_text()
    packed=list(map(int,re.search(r'titleMapPacked\[\].*?\{([^}]+)',title_map)[1].split(',')))
    decoded=[];cursor=0
    while cursor<len(packed):
        token=packed[cursor];cursor+=1
        if token&128:
            back=packed[cursor];cursor+=1;assert 0<back<=len(decoded)
            for _ in range(token&127):decoded.append(decoded[-back])
        else:decoded.append(token)
    assert len(decoded)==704
    entries=[(tile*32 if tile<54 else 0x8000+(tile-54)*32)for tile in decoded]
    append_section('title_map',b''.join(value.to_bytes(2,'little')for value in entries))
    append_section('cold_patterns',(ROOT/'.build/4bpp-game/cold-patterns.bin').read_bytes())
    append_section('sparse_patterns',(ROOT/'.build/4bpp-game/sparse-patterns.bin').read_bytes())
    if len(image)>131072:raise ValueError('Audio/actors exceed 128 KiB SPI RAM')
    (out/'voices.bin').write_bytes(image)
    manifest=dict(rom_sha256=ROM_SHA,format='Zelda3 fixed delta: high nibble first; delta+8; zero terminates',
        sample_rate=RATE,initial_dmc_dac=0,spi_base=0,bytes=len(image),clip_count=len(clips),
        sha256=hashlib.sha256(image).hexdigest(),clips=clips,requests=requests,
        audio_bytes=audio_bytes,actor_sections=sections,
        limitations=['Initial DMC DAC is seeded at power-on zero; prior unrelated SFX can change the original baseline.',
        'DMC output-bit phase at retrigger is approximated by restarting at the event boundary.'])
    (out/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
    header=['/* Generated by tools/build_voice_bank.py; Zelda3 PCM decoder ABI. */','#ifndef KUNGFU_VOICES_H','#define KUNGFU_VOICES_H',
        f'#define KUNGFU_PLAYER_FRAME_FIRST {player_frame_first}',f'#define KUNGFU_VOICE_RATE {RATE}UL',f'#define KUNGFU_VOICE_BANK_BYTES {len(image)}UL',f'#define KUNGFU_VOICE_COUNT {len(clips)}',f'#define KUNGFU_VOICE_CRC 0x{binascii.crc_hqx(image,0xffff):04x}u',
        '/* Directory entry = offset:u24le, first_level:s8. Offsets relative to voices.bin. */']
    header += [f'#define KUNGFU_ASSET_{section["name"].upper()} {section["offset"]}UL' for section in sections]
    header += [f'#define KUNGFU_VOICE_{c["name"].upper()} {c["id"]}' for c in clips]
    header += ['#endif','']
    (out/'voices.h').write_text('\n'.join(header))
    print(f'{len(clips)} clips, {len(image):,} bytes ({(len(image)+65535)//65536} SPI banks), {RATE} Hz.')
    for r in requests:
        print(f'Request {r["request"]:02x}: '+str([(e['frame'],hex(e['address']),e['rate']) for e in r['events']]))
    return manifest

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out',type=Path,default=ROOT/'.build/voice-bank')
    build(parser.parse_args().out)
