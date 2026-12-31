import sys
from struct import *
b=open(sys.argv[1] if len(sys.argv)>1 else 'gc/game','rb').read();out=bytearray(256)
entry,ph=unpack_from('>II',b,24);step,count=unpack_from('>HH',b,42)
def word(i,v):pack_into('>I',out,i,v)
word(224,entry);ix=[7,0]
for i in range(count):
 t,o,v,p,n,m,f,a=unpack_from('>8I',b,ph+i*step)
 if t!=1 or not m:continue
 assert 0x80003100<=v<v+m<=0x817fff00
 if m>n:word(216,v+n);word(220,m-n)
 if n:
  j=ix[f&1];ix[f&1]+=1
  assert n%32==0
  word(j*4,len(out));word(j*4+72,v);word(j*4+144,n);out+=b[o:o+n]
open(sys.argv[2] if len(sys.argv)>2 else 'BoltPit.dol','wb').write(out)
