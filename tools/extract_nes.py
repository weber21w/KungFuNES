"""Extract and validate the local NES reference; never modifies the ROM.

CHR previews use diagnostic grayscale, not inferred NES palette colors.
Run: python tools/extract_nes.py [--rom path] [--out directory]
"""
from pathlib import Path
import argparse
import hashlib
import json
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]

def decode_tile(tile):
    if len(tile) != 16:
        raise ValueError('A planar tile must contain 16 bytes')
    return bytes(((tile[y] >> (7-x)) & 1) | (((tile[y+8] >> (7-x)) & 1) << 1)
                 for y in range(8) for x in range(8))

def encode_tile(pixels):
    if len(pixels) != 64 or any(p > 3 for p in pixels):
        raise ValueError('Expected 64 pixels with indices 0..3')
    return bytes(sum(((pixels[y*8+x] >> plane) & 1) << (7-x) for x in range(8))
                 for plane in range(2) for y in range(8))

def read_rom(path):
    rom = path.read_bytes()
    if len(rom) < 16 or rom[:4] != b'NES\x1a':
        raise ValueError('Not an iNES ROM')
    if rom[7] & 0x0c == 0x08:
        raise ValueError('NES 2.0 headers are not supported by this reference tool')
    prg_size, chr_size = rom[4]*16384, rom[5]*8192
    prg_offset = 16 + (512 if rom[6] & 4 else 0)
    chr_offset = prg_offset + prg_size
    if not prg_size or not chr_size or len(rom) < chr_offset+chr_size:
        raise ValueError('Missing/truncated PRG or CHR ROM')
    return rom, rom[prg_offset:chr_offset], rom[chr_offset:chr_offset+chr_size], {
        'sha256': hashlib.sha256(rom).hexdigest(),
        'mapper': (rom[6] >> 4) | (rom[7] & 0xf0),
        'prg_bytes': prg_size, 'chr_bytes': chr_size,
        'prg_file_offset': prg_offset, 'chr_file_offset': chr_offset,
        'tile_count': chr_size//16,
        'preview_palette': 'Diagnostic grayscale; actual palettes and metasprites are in PRG/runtime state.'}

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--rom',type=Path,default=ROOT/'data/resources/Kung Fu (Japan, USA).nes')
    parser.add_argument('--out',type=Path,default=ROOT/'default/nes-reference')
    args=parser.parse_args()
    rom,prg,chr_data,info=read_rom(args.rom)
    args.out.mkdir(parents=True,exist_ok=True)
    (args.out/'patterns.chr').write_bytes(chr_data)
    atlas=Image.new('L',(128,((len(chr_data)//16+15)//16)*8))
    for index in range(len(chr_data)//16):
        tile=chr_data[index*16:index*16+16]
        pixels=decode_tile(tile)
        assert encode_tile(pixels)==tile, f'Round-trip mismatch: tile {index}'
        atlas.paste(Image.frombytes('L',(8,8),bytes(p*85 for p in pixels)),((index%16)*8,(index//16)*8))
    atlas.resize((atlas.width*3,atlas.height*3),Image.Resampling.NEAREST).save(args.out/'patterns.png')
    # CPU addresses apply to this 32 KiB NROM layout only. Signatures guard
    # the evidence; a different revision must be audited before using it.
    signatures={
        'knife_initial_speed': (0xbb84,'02 02 03 03 20 60 00 80'),
        'knife_normal_damage': (0xbfec,'a9 0c'),
        'knife_contact_x': (0xc096,'a5 0a 18 69 03 85 00 18 69 02 85 02'),
        'knife_contact_y': (0xc0a2,'a5 0b 18 69 04 85 03 18 69 03 85 01'),
        'knife_animation_states': (0xbb90,'03 04 05 06'),
        'knife_pose_duration': (0xbedb,'a9 0e 95 2b'),
        'knife_launch_heights': (0xbb75,'90 a8'),
        'knife_launch_left': (0xbeb0,'a9 01 9d ec 03 a9 f8'),
        'knife_launch_right': (0xbeb9,'a9 11 9d ec 03 a9 08'),
        'escape_deadline': (0xa5ee,'ad 77 03 c9 48 b0 58'),
        'escape_release_rates': (0xa5f5,'e8 c9 30 b0 06 e8 c9 20 b0 01 e8'),
        'escape_success_counter': (0xa649,'a9 02 d0 05'),
        'grab_drain_intervals': (0x9b93,'05 05 04 04 03 07 06 06 05'),
        'grab_drain_one_point': (0xa78c,'a9 01 8d 7a 03 a2 06 4c 62 c4'),
        'grab_drain_rate_bank': (0xa77a,'a5 6b d0 07 a5 00 18 69 04 85 00'),
        'gripper_dispatch': (0x9bae,'fe ad ea ad'),
        'gripper_contact_entry': (0xadfe,'20 e3 b1 b5 9f c9 01'),
        'gripper_attachment_offsets': (0xa143,'08 f8 0c f4 10 f0 14 ec'),
        'gripper_contact_bounds': (0xa14b,'02 fa 06 fe'),
        'ground_hit_reaction': (0xa864,'a9 0a 85 23 a9 00 85 68'),
        'air_hit_redirect': (0xbdb5,'00 01 02 03 04 04 04 03 02 00'),
        'ground_hurt_tops': (0xbb94,'92 9c 00 00 92'),
        'ground_hurt_bottoms': (0xbb99,'bd b8 00 00 b8'),
        'air_hurt_tops': (0xbb9e,'8f 8a 86 82 7c 7f 82 86 8a 8f'),
        'air_hurt_bottoms': (0xbba8,'b2 af ac a8 a0 a4 a8 ac af b2'),
        'air_hurt_x': (0xbbb2,'04 fc'),
        'staff_strike_bounds': (0xbca2,'90 a0 98 a8 12 12 1c 1c'),
        'attack_reach': (0xbc18,'0a 0e 0a 0e 0a 0c 08 08 08 08 08 0b'),
        'enemy_left_extents': (0xbbe8,'04 04 04 04 08 00'),
        'enemy_right_extents': (0xbbfa,'04 04 04 04 04 06'),
        'enemy_top_offsets': (0xbbc4,'0a 1a 0a 0a'),
        'enemy_bottom_offsets': (0xbbd6,'30 30 30 30'),
        'staff_type': (0x858b,'a6 5f 8a 18 69 03 85 8c'),
        'staff_damage': (0xbc70,'0d 09 0d 09 00 19'),
        'attack_vertical_bounds': (0xbc0c,'96 96 a0 b0 78 87 a0 a0 a3 b8 80 98'),
        'chain_start_state': (0xa564,'a9 02 d0 02 a9 03 85 01'),
        'attack_latch_gate': (0xa587,'a5 02 5d 6b 03 25 02 f0 b2'),
        'attack_durations': (0x9b8e,'05 0c 07 02 00'),
        'air_attack_gate': (0xa4cd,'a5 68 c9 04 90 09 c9 06 b0 05 a9 05'),
        'ground_active_state': (0xc208,'a5 69 c9 0f 90 0a 29 04 d0 12 a5 68 c9 01'),
        'walk_fraction': (0xa6d1,'a2 01 ad 9e 04 18 69 20 8d 9e 04 90 01 e8'),
        'jump_durations': (0x9b82,'01 02 02 03 03 0c 03 02 02 02 02'),
        'jump_y_positions': (0x9b9c,'87 84 7c 78 74 6c 70 74 78 7c 84'),
        'initial_health_48': (0x85ea,'a9 30 8d a5 04 8d a6 04'),
        'escape_input_mask': (0xa5d5,'a5 6a 29 cf'),
        'escape_elapsed_counter': (0xa5cb,'ee 77 03 30 7d'),
        'escape_four_changes': (0xa5e2,'ee 78 03 ad 78 03 c9 04'),
        'escape_reset': (0xa64d,'a9 00 8d 77 03 8d 78 03'),
    }
    evidence={}
    if info['mapper']==0 and len(prg)==32768:
        for name,(address,signature) in signatures.items():
            expected=bytes.fromhex(signature)
            actual=prg[address-0x8000:address-0x8000+len(expected)]
            evidence[name]={'cpu_address':hex(address),'expected':signature,'matches':actual==expected}
    info['code_evidence']=evidence
    (args.out/'manifest.json').write_text(json.dumps(info,indent=2)+'\n')
    print(f"Extracted {info['tile_count']} tiles, {len(chr_data)} bytes, mapper {info['mapper']}.")
    print('PASS: every CHR tile decodes and re-encodes byte-for-byte.')
    print(json.dumps(evidence,indent=2))

if __name__=='__main__':
    main()
