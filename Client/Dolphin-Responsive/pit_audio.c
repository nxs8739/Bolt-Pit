// Bolt Pit audio. GPL-3.0-only. Samples credited in COPYING.txt.
#include "pit_audio.h"
#include "pit.h"
#include "doomstat.h"
#include "p_local.h"
#include "tables.h"
#include <math.h>
#include <string.h>

typedef struct {const int16_t *pcm; int frames;} Sample;
#include "soundbank.inc"
typedef struct {const int16_t *pcm; int left,right,remaining,priority;} Voice;
// Enough for overlapping tails of all eight automatics, plus other events.
enum { VOICES=48 };
static Voice voices[VOICES];
static int listeners, last_hurt[8];

void quiet(void){
    unsigned state=audio_lock();
    memset(voices,0,sizeof voices);
    audio_unlock(state);
}
void sound_begin(int split_screen){
    quiet();
    listeners=1+split_screen;
    for(int i=0;i<8;i++) last_hurt[i]=-100;
}

// Run on game thread. Snapshot coordinates only, never retain game pointers.
void sound_event(enum Cue cue,const mobj_t *source){
    if(silent_replay || !listeners || !source || !source->player) return;
    int owner=source->player-players;
    int local=owner==me || (listeners==2 && owner==1);
    if(cue==BP_HURT){
        if(!local || gametic-last_hurt[owner]<9) return;
        last_hurt[owner]=gametic;
    }
    if(cue==BP_SPAWN) last_hurt[owner]=-100;
    int left=0,right=0;
    if(local) left=right=128;
    else for(int j=0;j<listeners;j++){
        const mobj_t *ear=players[me+j].mo;
        if(!ear) continue;
        double x=(source->x-ear->x)/65536.0, y=(source->y-ear->y)/65536.0;
        double d=sqrt(x*x+y*y);
        unsigned a=ear->angle>>ANGLETOFINESHIFT;
        double pan=(x*finesine[a]-y*finecosine[a])/(65536.0*(1+d));
        double gain=91.0/(1+d/480.0);
        // Combine both listeners into a single shared stereo mix.
        left+=(int)(gain*(1-.73*pan)); right+=(int)(gain*(1+.73*pan));
    }
    if(!local){left/=listeners;right/=listeners;}
    if(!(left|right)) return;
    int priority=left+right+(cue>=BP_HURT?200:0)+(local?512:0);
    unsigned state=audio_lock();
    int slot=0;
    for(int i=0;i<VOICES;i++){
        if(!voices[i].remaining){slot=i;break;}
        if(voices[i].priority<voices[slot].priority)slot=i;
    }
    if(!voices[slot].remaining || voices[slot].priority<=priority)
        voices[slot]=(Voice){bank[cue].pcm,left,right,bank[cue].frames,priority};
    audio_unlock(state);
}

static int16_t limit(int value){
    int x=value/256;
    int magnitude=abs(x);
    if(magnitude<=24000)return x;
    int excess=magnitude-24000;
    int peak=24000+8700-75690000/(8700+excess);
    return x<0?-peak:peak;
}

// Single consumer. No allocations, game logic or floating point in DMA IRQ.
void sound_mix(int16_t *out,int frames){
    static int accum[512];
    while(frames>0){
        int n=frames>256?256:frames;
        memset(accum,0,2*n*sizeof(int));
        music_mix(accum,n);
        for(int i=0;i<VOICES;i++){
            Voice *v=&voices[i];
            if(!v->remaining)continue;
            int k=v->remaining<n?v->remaining:n;
            for(int j=0;j<k;j++){
                int x=*v->pcm++;
                accum[2*j]+=x*v->left;
                accum[2*j+1]+=x*v->right;
            }
            v->remaining-=k;
        }
        for(int j=0;j<n;j++){
#ifdef GEKKO
            // The GameCube DMA stream stores right before left.
            *out++=limit(accum[2*j+1]); *out++=limit(accum[2*j]);
#else
            *out++=limit(accum[2*j]); *out++=limit(accum[2*j+1]);
#endif
        }
        frames-=n;
    }
}
