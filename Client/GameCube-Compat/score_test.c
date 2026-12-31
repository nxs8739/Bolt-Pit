// Test fixture only. Aim a scripted human at visible opponents to reach 50 frags.
#define main game_main
#include "arena.c"
#undef main
#include <assert.h>
int main(void){
 char*av[]={"BoltPit","-iwad","freedm.wad","-warp","1","-nosound","-mb","4","-deathmatch","-solo-net","-nogui",NULL};
 init();doomgeneric_Create(11,av);silent_replay=1;
 for(int map=0;map<5;map++){
  room_start(map);net_mask=1;
  char path[40];sprintf(path,"score%d.bin",map+1);FILE*f=fopen(path,"wb");assert(f);
  for(;;){
   mobj_t *a=players[0].mo;int near=9999,turn=0;
   for(int j=1;j<8;j++){
    mobj_t*b=players[j].mo;
    int d=P_AproxDistance(b->x-a->x,b->y-a->y)>>16;
    if(players[j].health>0 && d<near && P_CheckSight(a,b)){
     near=d;turn=(int32_t)(R_PointToAngle2(a->x,a->y,b->x,b->y)-a->angle)>>16;
    }
   }
   int rot=near==9999?(gametic%90<32?60:0):turn/16;
   Move m[8]={{gametic%105<50?9:-9,near>260?35:0,rot>100?-100:rot< -100?100:-rot,abs(turn)<900}};
   fwrite(m,1,32,f);
   if(step(m))break;
  }
  fclose(f);printf("SCORE %d %d %d\n",map+1,gametic,score[leader]);
 }
}
