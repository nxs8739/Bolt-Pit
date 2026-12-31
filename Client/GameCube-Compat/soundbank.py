"""Build native-endian C arrays from the six approved 32 kHz mono inputs."""
import glob, wave, struct
files=['auto','03-*','05-*','07-*','11-*','12-*']
with open('soundbank.inc','w') as out:
 for i,pattern in enumerate(files):
  path,=glob.glob('sounds/'+pattern+'.wav')
  with wave.open(path) as f:
   assert f.getparams()[:3]==(1,2,32000)
   data=list(struct.unpack('<%dh'%f.getnframes(),f.readframes(f.getnframes())))
  # Trim only the silence used to separate preview clips.
  while data[-1]==0:data.pop()
  out.write('static const int16_t sample%d[]={\n'%i)
  for j in range(0,len(data),20):out.write(','.join(map(str,data[j:j+20]))+',\n')
  out.write('};\n')
 out.write('static const Sample bank[]={\n')
 for i in range(len(files)):out.write('{sample%d,sizeof sample%d/sizeof(int16_t)},\n'%(i,i))
 out.write('};\n')
