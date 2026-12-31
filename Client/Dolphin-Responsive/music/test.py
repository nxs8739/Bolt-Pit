"""Verify both complete loops, pauses and restarts against Python 3.11's IMA decoder."""
from pathlib import Path
import subprocess, tempfile, audioop, numpy as np
with tempfile.TemporaryDirectory() as tmp:
    src=Path(tmp)/'test.c'
    exe=Path(tmp)/'test'
    src.write_text("""
#include <stdio.h>
#include <stdlib.h>
#include "pit_audio.h"
unsigned audio_lock(void){return 0;}
void audio_unlock(unsigned s){}
static void block(int frames){
 int x[514]={0};
 music_mix(x,frames);
 fwrite(x,sizeof(int),2*frames,stdout);
}
int main(int argc,char **argv){
 int n=atoi(argv[1]);
 enum Song song=atoi(argv[2])?SONG_MATCH:SONG_MENU;
 music_play(song);
 while(n>257){block(257);n-=257;}block(n);
 music_pause(1);block(256);block(256);
 music_pause(0);block(256);
 music_play(song);block(256);
}
""")
    subprocess.run(['cc','-I.',src,'pit_music.c','asset.S','-o',exe],check=True)
    for i,name in enumerate(['Metadata','Paranoia']):
        data=Path('music/'+name+'.ima').read_bytes()
        raw=np.frombuffer(audioop.adpcm2lin(data,2,None)[0],dtype=np.int16).astype(np.int32)
        ref=np.empty(raw.size*2,np.int32)
        ref[1::2]=raw
        ref[::2]=(np.insert(raw[:-1],0,0)+raw)/2
        n=len(ref)+1024
        result=np.frombuffer(subprocess.check_output([exe,str(n),str(i)]),dtype=np.int32).reshape(-1,2)
        assert np.array_equal(result[:,0],result[:,1])
        x=result[:,0]
        g=[190,68][i]
        assert np.array_equal(x[g:len(ref)],ref[g:]*g)
        assert np.array_equal(x[len(ref):n],ref[:1024]*g)
        assert not x[n+256:n+512].any()
        assert np.array_equal(x[n+512+g:n+768],ref[1024+g-1+g:1024+g-1+256]*g)
        assert np.array_equal(x[-256:],x[:256])
        print('PASS',name,len(ref),'frames, both channels, full loop, pause, resume, restart')
