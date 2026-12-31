#!/usr/bin/env python3
"""Bolt Pit BP4 rotating room. GPL-3.0-only. Python 3.9+ and Linux referee."""
import argparse
from dataclasses import dataclass
from pathlib import Path
import secrets
import select
import socket
import struct
import subprocess
import time

DEFAULT_MASTER = 'https://boltpit-sb.duckdns.org'
HZ = 35
LIMIT = 21000
INTERMISSION = 6
TIMEOUT = 8
HEADER = struct.Struct('!4s8sIBBHHB')
INPUT = struct.Struct('!4s8sIHHbbbB')
ZERO = bytes(8)
NAMES = ('Natural Station','Tech Test','Temple of Ammon','Detached Grounds','Refinery')

def log(*items):
    print(*items, flush=True)

@dataclass
class Peer:
    key: bytes
    slot: int
    seen: float
    ready: bool = False
    seq: int = -1
    move: bytes = bytes(4)
    sent: float = -1
    burst: float = -1

class Room:
    def __init__(self, rotation, ref):
        self.rotation = rotation
        self.index = 0
        self.ref = ref
        self.pending = {}
        self.peers = {}
        self.round = secrets.randbelow(0xfffffffe)+1
        self.history = []
        self.next_tick = None
        self.change = None
        self.retired = 0

    def begin(self, now):
        self.round = self.round % 0xffffffff + 1
        self.history.clear()
        self.change = None
        self.retired = 0
        self.map = self.rotation[self.index]
        for p in self.peers.values():
            p.ready = False
            p.move = bytes(4)
        self.ref.stdin.write(bytes([self.map]))
        self.ref.stdin.flush()
        if self.ref.stdout.read(1) != b'R':
            raise RuntimeError('Referee failed to initialize')
        self.next_tick = now + .25
        log('Starting', self.map, NAMES[self.map-1], '10 min / 50 frags')

    def remove(self, addr):
        p = self.peers.pop(addr)
        self.retired |= 1 << p.slot
        log('Left slot', p.slot+1)
        if not self.peers:
            # Terminate the current simulation before accepting a new first player.
            if self.change is None:
                self.ref.stdin.write(b'X')
                self.ref.stdin.flush()
            else:
                self.index = (self.index+1) % len(self.rotation)
            self.change = self.next_tick = None
            self.history.clear()
            log('Empty, waiting for one player')

    def advance(self, now):
        for addr,p in list(self.peers.items()):
            if now-p.seen >= TIMEOUT:
                self.remove(addr)
        if not self.peers:
            return
        if self.change is not None:
            if now >= self.change:
                self.index = (self.index+1) % len(self.rotation)
                self.begin(now)
            return
        for _ in range(8):
            if now < self.next_tick:
                break
            moves = bytearray(33)
            for p in self.peers.values():
                bit = 1 << p.slot
                if p.ready and not self.retired & bit:
                    moves[0] |= bit
                    if now-p.seen < .3:
                        off = 1+4*p.slot
                        moves[off:off+4] = p.move
            self.retired = 0
            self.history.append(bytes(moves))
            self.ref.stdin.write(b'T'+moves)
            self.ref.stdin.flush()
            result = self.ref.stdout.read(1)
            self.next_tick += 1/HZ
            if result == b'E':
                log('Round ended at tick',len(self.history),'next map in',INTERMISSION,'seconds')
                self.change = now+INTERMISSION
                break
            if result != b'.' or len(self.history) >= LIMIT:
                raise RuntimeError('Referee lost sync')

    def handle(self, msg, addr, now, send):
        if len(msg) != INPUT.size:
            return
        kind,key,rnd,tick,seq,x,y,t,b = INPUT.unpack(msg)
        if kind not in (b'BP4I',b'BP4X') or tick>LIMIT or b>7:
            return
        if key==ZERO:
            if kind!=b'BP4I' or rnd or tick:
                return
            if addr not in self.pending and len(self.pending)>=128:
                self.pending.pop(next(iter(self.pending)))
            if addr not in self.pending or now-self.pending[addr][1]>5:
                self.pending[addr]=(secrets.token_bytes(8),now)
            send(b'BP4C'+self.pending[addr][0])
            return
        p=self.peers.get(addr)
        if p is None or p.key!=key:
            pending=self.pending.get(addr)
            if not pending or key!=pending[0] or now-pending[1]>5 or kind!=b'BP4I' or rnd:
                return
            del self.pending[addr]
            if p is None:
                if len(self.peers)==8:
                    send(b'BP4F'+key)
                    return
                slot=min(set(range(8))-{q.slot for q in self.peers.values()})
            else:
                slot=p.slot
                self.retired |= 1<<slot
            p=self.peers[addr]=Peer(key,slot,now)
            log('Joined slot',slot+1)
            if self.next_tick is None:
                self.begin(now)
        if p.seq>=0 and not 0 < ((seq-p.seq)&65535) < 32768:
            return
        p.seq=seq
        if kind==b'BP4X':
            self.remove(addr)
            return
        p.seen=now
        if now-p.sent < .009:
            return
        p.sent=now
        if rnd!=self.round:
            send(struct.pack('!4s8sIIBB',b'BP4R',key,rnd,self.round,p.slot,self.map))
            return
        live=len(self.history)
        if tick>live:
            return
        if live-tick<=10:
            p.ready=True
        clamp=lambda n,limit:max(-limit,min(limit,n))
        p.move=struct.pack('!bbbB',clamp(x,48),clamp(y,56),clamp(t,110),b)
        # Short reliable-by-retry windows for late joiners. Normal play needs one packet.
        if live-tick>32:
            if now-p.burst<.035:
                return
            p.burst=now
        for pos in range(tick,min(tick+256,max(tick+1,live)),32):
            frames=self.history[pos:pos+32]
            send(HEADER.pack(b'BP4T',key,rnd,p.slot,self.map,live,pos,len(frames))+b''.join(frames))

def maps(s):
    try:
        values=[int(i) for i in s.split(',')]
        if values and all(1<=v<=5 for v in values):
            return values
    except ValueError:
        pass
    raise argparse.ArgumentTypeError('use map numbers 1-5, e.g. 1,3,5')

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bind',default='0.0.0.0')
    parser.add_argument('--maps',type=maps,default='1,2,3,4,5',help='rotation order, or a single map number')
    listing=parser.add_mutually_exclusive_group()
    listing.add_argument('--master',metavar='URL',default=DEFAULT_MASTER,
                         help='override the default directory (%(default)s)')
    listing.add_argument('--private',action='store_true',
                         help='disable all directory communication, keep direct joins')
    args=parser.parse_args()
    exe=Path(__file__).resolve().with_name('bolt-referee')
    if not exe.is_file():
        parser.error('Missing bolt-referee. Run make T=head referee')
    with socket.socket(socket.AF_INET,socket.SOCK_DGRAM) as sock:
        sock.bind((args.bind,46464))
        sock.setblocking(False)
        ref=subprocess.Popen([str(exe),'--referee'],stdin=subprocess.PIPE,stdout=subprocess.PIPE)
        try:
            room=Room(args.maps,ref)
            advertiser=None
            if not args.private:
                try:
                    from advertiser import Advertiser
                    advertiser=Advertiser(args.master,args.maps,sock.getsockname()[1])
                except Exception as exc:
                    log('Advertising disabled:',exc)
            log('BP4 UDP',sock.getsockname(),'rotation',args.maps,'ready for 1-8 humans')
            while True:
                now=time.monotonic()
                room.advance(now)
                if ref.poll() is not None:
                    raise RuntimeError('Referee exited')
                if advertiser is not None and now >= advertiser.due:
                    advertiser.offer(now,room.rotation[room.index],len(room.peers))
                if select.select([sock],[],[],.004)[0]:
                    try:
                        data,addr=sock.recvfrom(128)
                        room.handle(data,addr,time.monotonic(),lambda payload:sock.sendto(payload,addr))
                    except (BlockingIOError,ConnectionRefusedError):
                        pass
        except KeyboardInterrupt:
            pass
        finally:
            ref.terminate()
            ref.wait()

if __name__=='__main__':
    main()
