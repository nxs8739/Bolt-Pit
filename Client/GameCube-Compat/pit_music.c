// GPL-3.0-only. Raw 16 kHz mono IMA ADPCM, high nibble first.
// State belongs to the mixer. Game-thread changes use the same lock as SFX.
#include "pit_audio.h"
#include <stddef.h>
extern const unsigned char metadata[], metadata_end[], paranoia[], paranoia_end[];
static const int steps[89]={
 7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,
 50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,
 253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,
 1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,
 3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,
 10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,
 27086,29794,32767
};
static const int adjust[8]={-1,-1,-1,-1,2,4,6,8};
static const unsigned char *begin,*cursor,*end;
static int phase,index_step,predictor,sample,gain,volume,target;

void music_play(enum Song song){
    unsigned lock=audio_lock();
    begin=cursor=song==SONG_MENU?metadata:paranoia;
    end=song==SONG_MENU?metadata_end:paranoia_end;
    phase=index_step=predictor=sample=gain=0;
    volume=target=song==SONG_MENU?190:68;
    audio_unlock(lock);
}
void music_pause(int paused){
    unsigned lock=audio_lock();
    target=paused?0:volume;
    audio_unlock(lock);
}

static inline int decode(int code){
    int step=steps[index_step], d=step>>3;
    if(code&4)d+=step;
    if(code&2)d+=step>>1;
    if(code&1)d+=step>>2;
    predictor+=(code&8)?-d:d;
    if(predictor>32767)predictor=32767;
    if(predictor< -32768)predictor=-32768;
    index_step+=adjust[code&7];
    if(index_step<0)index_step=0;
    if(index_step>88)index_step=88;
    return predictor;
}

// One encoded byte covers four output frames. Interpolate to 32 kHz.
// Accumulate equally into both channels, leaving stereo effects intact.
void music_mix(int *out,int frames){
    if(!begin)return;
    for(int i=0;i<frames;i++,out+=2){
        if(gain<target)gain++;
        else if(gain>target)gain--;
        if(!gain)return;
        if(!(phase&1)){
            if(cursor==end){
                cursor=begin;
                predictor=index_step=0;
            }
            int old=predictor;
            int code=phase?(*cursor++ & 15):(*cursor >> 4);
            sample=(old+decode(code))/2;
        }else sample=predictor;
        phase=(phase+1)&3;
        out[0]+=sample*gain;
        out[1]+=sample*gain;
    }
}
