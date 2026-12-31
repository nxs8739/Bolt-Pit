from struct import *
f=open('../freedm-0.13.0/freedm.wad','rb').read()
_,n,o=unpack_from('<4sII',f)
L=[(k.rstrip(b'\0'),f[p:p+s]) for p,s,k in iter_unpack('<II8s',f[o:o+16*n])]
M=[]
names={b'SKY1'}
for slot,source in enumerate((2,1,6,10,21),1):
 m=L[(source-1)*11:source*11]
 assert m[0][0]==('MAP%02d'%source).encode()
 m[0]=(('MAP%02d'%slot).encode(),b'')
 things=[a for a in iter_unpack('<5h',m[1][1]) if a[3] in (11,14,2011,2012,2018,2019)]
 assert len({a[:2] for a in things if a[3]==11})>=8
 m[1]=(b'THINGS',b''.join(pack('<5h',*a) for a in things))
 lines=bytearray(m[2][1])
 assert m[2][0]==b'LINEDEFS'
 for offset in range(6,len(lines),14):
  special=unpack_from('<H',lines,offset)[0]
  if special in (11,51,52,124):pack_into('<H',lines,offset,0)
  if special==97:assert any(a[3]==14 for a in things)
 m[2]=(b'LINEDEFS',bytes(lines))
 names.update(x.rstrip(b'\0') for side in iter_unpack('<hh8s8s8sh',m[3][1]) for x in side[2:5])
 M.extend(m)
base=dict(L);p=base[b'PNAMES'];tex=base[b'TEXTURE1'];keep=set()
for j in range(unpack_from('<i',tex)[0]):
 off=unpack_from('<i',tex,4+4*j)[0]
 if tex[off:off+8].rstrip(b'\0') in names:
  for i in range(unpack_from('<h',tex,off+20)[0]):
   a=4+8*unpack_from('<H',tex,off+26+i*10)[0];keep.add(p[a:a+8].rstrip(b'\0'))
patches=set(k for k,d in L[2305:3361])
body=bytearray();D=bytearray();seen={}
for k,d in M+[(k,d) for k,d in L[352:951] if not k.startswith((b'D_',b'DS',b'DEMO'))]+L[951:]:
 if k in base and k not in keep and k in patches:d=base[b'SKY1']
 if d not in seen:seen[d]=12+len(body);body+=d+bytes(-len(d)%4)
 D+=pack('<ii8s',seen[d],len(d),k)
open('game.wad','wb').write(pack('<4sii',b'IWAD',len(D)//16,len(body)+12)+body+D)
