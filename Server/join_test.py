"""Integration test: UDP loopback port 46464. Run after make T=head referee."""
import os,sys,subprocess,time,signal,tempfile
from pathlib import Path
os.chdir(Path(__file__).resolve().parent)
def test():
    children=[]
    server=subprocess.Popen([sys.executable,'server.py','--private','--bind','127.0.0.1','--maps','3,5'])
    with tempfile.TemporaryDirectory() as tmp:
        def add(ticks):
            path=Path(tmp)/str(len(children))
            with path.open('w') as out:
                p=subprocess.Popen(['./head/game'],env=dict(os.environ,NETTEST=str(ticks)),stdout=out)
            children.append((p,path))
            return p
        try:
            time.sleep(.5)
            assert server.poll() is None
            first=add(655)
            time.sleep(1.2)
            lost=add(655)
            time.sleep(.5)
            for _ in range(6):add(620)
            time.sleep(1)
            assert add(120).wait(timeout=5)==3
            lost.kill()
            lost.wait()
            time.sleep(9)
            again=add(550)
            assert again.wait(timeout=12)==0
            for p,path in children:
                if p not in (lost,children[8][0]):assert p.wait(timeout=12)==0
            def data(path):
                return [s for s in path.read_text().splitlines() if s.startswith('CHECK ')]
            baseline=data(children[0][1])
            assert len(baseline)==655
            for p,path in children[1:]:
                values=data(path)
                assert values==baseline[:len(values)]
            masks=[int(s.split()[-1]) for s in baseline]
            assert masks[0]==1 and masks[-1]==1
            full=masks.index(255)
            drop=masks.index(253,full)
            masks.index(255,drop)
            print('PASS solo, late joins, full room, timeout, bot takeover, rejoin, graceful exits and tick comparison')
        finally:
            for p,_ in children:
                if p.poll() is None:p.kill()
            server.send_signal(signal.SIGINT)
            server.wait()
if __name__=='__main__':test()
