"""Verify the padded single-file ROM and its embedded asset bank."""
import binascii,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
payload=(ROOT/'.build/voice-bank/voices.bin').read_bytes()
assert len(payload)<=131072
for filename in sys.argv[1:] or ('KungFu.uze',):
    name=Path(filename).stem
    image=(ROOT/'default'/filename).read_bytes()
    assert image[:6]==b'UZEBOX'
    size=int.from_bytes(image[8:12],'little')
    assert 0<size<=61440
    assert int.from_bytes(image[0x195:0x199],'little')==len(payload)
    assert len(image)==61952+len(payload)
    assert image[512+size:61952]==bytes([255])*(61440-size)
    assert image[61952:]==payload
    assert binascii.crc32(image[512:512+size])==int.from_bytes(image[0x14e:0x152],'little')
    print(f'PASS {name}.uze: program CRC, FF padding, dependency header and exact embedded assets; {len(image):,} bytes, one deployment file.')
