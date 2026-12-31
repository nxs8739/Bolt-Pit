"""Loopback integration test. Use an isolated test host, UDP 46464. GPL-3.0-only."""
import os, subprocess,sys,time,threading
from pathlib import Path
import server
os.chdir(Path(__file__).resolve().parent)
if __name__ == '__main__' and '--accelerate' in sys.argv:
    # Speed the wall clock only. All game tics and round limits are unchanged.
    sys.argv=['server.py','--private','--bind','127.0.0.1']
    orig=server.Room.advance
    def fast(self,now):
        if self.next_tick and not self.change and 12<len(self.history)<20850:
            self.next_tick=now-7/server.HZ
        orig(self,now)
    server.Room.advance=fast
    server.INTERMISSION=1.5
    server.main()
elif __name__ == '__main__':
    proc=subprocess.Popen([sys.executable,__file__,'--accelerate'])
    clients=[]
    try:
        time.sleep(.5)
        assert proc.poll() is None
        def run(name):
            with open(name,'w') as f:
                clients.append(subprocess.Popen(['./head/game'],env=dict(os.environ,NETTEST='106000'),stdout=f))
        run('rotation-a.log')
        time.sleep(1.5)
        run('rotation-b.log')
        for child in clients:
            assert child.wait(timeout=130)==0
        def trace(name):
            return [s for s in Path(name).read_text().splitlines() if s.startswith('CHECK ')]
        a=trace('rotation-a.log')
        b=trace('rotation-b.log')
        print('Starts', [s for s in a if s.split()[2]=='1'])
        assert len(a)==106000 and a==b, next(((s,t) for s,t in zip(a,b) if s!=t),None)
        assert [s.split()[1] for s in a if s.split()[2]=='1'][:6]==list('123451')
        print('PASS two clients, 106000 identical ticks, automatic rotation and wrap')
    finally:
        for child in clients:
            if child.poll() is None:child.kill()
        proc.send_signal(2);proc.wait()
