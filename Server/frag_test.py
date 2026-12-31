"""Replay deterministic scoring fixtures through the production server referee."""
from pathlib import Path
import subprocess
with subprocess.Popen(['./bolt-referee','--referee'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL) as p:
    for map_id in range(1,6):
        p.stdin.write(bytes([map_id]))
        p.stdin.flush()
        assert p.stdout.read(1)==b'R'
        path=Path('score%d.bin'%map_id)
        data=path.read_bytes()
        assert 0<len(data)<21000*32
        for offset in range(0,len(data),32):
            p.stdin.write(b'T\x01'+data[offset:offset+32])
            p.stdin.flush()
            assert p.stdout.read(1)==(b'E' if offset+32==len(data) else b'.')
        print('PASS referee frag limit',map_id,len(data)//32)
        path.unlink()
