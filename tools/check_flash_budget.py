"""Refuse to package a game that packrom would truncate at the 60 KiB limit."""
import subprocess,sys
limit=60*1024
sections={}
for line in subprocess.check_output(['avr-size','-A',sys.argv[1]],text=True).splitlines():
    fields=line.split()
    if len(fields)>=2 and fields[0] in ('.text','.data'):sections[fields[0]]=int(fields[1])
size=sum(sections.values())
if not sections or size>limit:raise SystemExit(f'Flash budget exceeded: {size:,}/{limit:,} bytes; refusing truncated UZE')
print(f'PASS bootloader flash budget: {size:,}/{limit:,} bytes.')
