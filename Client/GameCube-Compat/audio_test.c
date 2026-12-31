// GPL-3.0-only. Separate test executable. Run make T=head audio-test.
#define main game_main
#include "arena.c"
#undef main
#include "pit_audio.c"
#include "r_state.h"
#include <assert.h>
static int16_t samples[8192];
static int energy(int channel){
 int sum=0;
 for(int i=channel;i<8192;i+=2)sum+=abs(samples[i]);
 return sum;
}
static int heard(void){
 sound_mix(samples,4096);
 return energy(0)+energy(1);
}
static int playing(enum Cue cue){
 for(int i=0;i<VOICES;i++)if(voices[i].remaining && voices[i].pcm==bank[cue].pcm)return 1;
 return 0;
}
int main(void){
 char *av[]={"BoltPit","-iwad","freedm.wad","-warp","1","-nosound","-mb","4","-deathmatch","-solo-net","-nogui",NULL};
 init();doomgeneric_Create(11,av);
 humans=count=8;start();assert(!heard());
 for(int n=0;n<8;n++){
  me=n;sound_begin(0);
  for(int actor=0;actor<8;actor++)for(int cue=0;cue<=5;cue++){
   quiet();sound_event(cue,players[actor].mo);
   assert((heard()>0)==(cue!=BP_HURT||actor==n));
  }
 }
 puts("PASS 384 listener / actor / cue combinations");
 me=0;sound_begin(1);
 sound_event(BP_HURT,players[1].mo);assert(heard());quiet();
 sound_event(BP_HURT,players[2].mo);assert(!heard());
 sound_event(BP_AUTO,players[2].mo);assert(heard());quiet();
 puts("PASS shared split-screen listeners and remote shots");
 sound_begin(0);
 mobj_t *ear=players[0].mo,fake=*players[1].mo;
 ear->angle=0;fake.x=ear->x;fake.y=ear->y+80*FRACUNIT;
 sound_event(BP_AUTO,&fake);int near=heard();assert(energy(0)>energy(1));quiet();
 fake.y=ear->y-1100*FRACUNIT;
 sound_event(BP_AUTO,&fake);int far=heard();assert(energy(1)>energy(0)&&near>far&&far);quiet();
 for(int i=0;i<80;i++)sound_event(BP_SHOT,ear);
 assert(heard());for(int i=0;i<8192;i++)assert(abs(samples[i])<32767);
 quiet();assert(!heard());
 sound_event(BP_TELE,ear);assert(heard());
 for(int i=0;i<10;i++)heard();
 assert(!heard());puts("PASS pan, attenuation, saturation, cancel and natural end");
 humans=count=2;arena=1;start();step(pad);quiet();
 P_DamageMobj(players[1].mo,NULL,NULL,5);assert(!heard());
 P_DamageMobj(players[0].mo,NULL,NULL,5);assert(playing(BP_HURT));assert(heard());quiet();
 P_DamageMobj(players[1].mo,NULL,NULL,250);assert(playing(BP_DEATH));assert(heard());quiet();
 for(int i=0;i<140&&!playing(BP_SPAWN);i++)step(pad);
 assert(playing(BP_SPAWN));assert(heard());quiet();
 int l=0;while(l<numlines&&lines[l].special!=97)l++;assert(l<numlines);
 assert(EV_Teleport(&lines[l],0,players[1].mo));assert(playing(BP_TELE));assert(heard());quiet();
 puts("PASS game damage, death, rebirth and Tech Test teleport events");
 start();
 for(int i=0;i<60;i++)step(pad);
 pad[1].b=1;
 int shots=0;
 for(int i=0;i<35;i++){quiet();step(pad);if(playing(BP_AUTO))shots++;}
 assert(shots==9);
 pad[1].b=4;step(pad);pad[1].b=0;
 for(int i=0;i<60;i++)step(pad);
 quiet();pad[1].b=1;for(int i=0;i<15&&!playing(BP_SHOT);i++)step(pad);assert(playing(BP_SHOT));assert(heard());
 puts("PASS remote automatic cadence and shotgun after switching");
 return 0;
}
