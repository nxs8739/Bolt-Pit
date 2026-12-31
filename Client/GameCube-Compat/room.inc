// BP4 online room. Included by arena.c. GPL-3.0-only.
static void room_start(int map){
 online=1;split=0;arena=map;count=8;minutes=10;fragLimit=50;
 previous_mask=net_mask=0;
 start();
}
#ifdef HEADLESS
#include <unistd.h>
// Private pipe between server.py and the same simulation used by clients.
static int referee_loop(FILE *answers){
 int map;
 silent_replay=1;me=0;
 while((map=getchar())!=EOF){
  if(map<1||map>5)return 4;
  room_start(map-1);
  fputc('R',answers);fflush(answers);
  for(;;){
   int cmd=getchar();
   if(cmd=='X')break;
   if(cmd!='T')return 5;
   Move moves[8];net_mask=getchar();
   if(net_mask<0||fread(moves,1,32,stdin)!=32)return 6;
   int end=step(moves);
   fputc(end?'E':'.',answers);fflush(answers);
   if(end)break;
  }
 }
 return 0;
}
#endif
#ifndef GEKKO
static void trace_tick(void){
 unsigned hash=0;
 for(int i=0;i<8;i++){
  player_t*p=&players[i];hash=hash*31+p->mo->x;hash=hash*31+p->mo->y;
  hash=hash*31+p->mo->angle;hash=hash*31+p->health+score[i]*256;
 }
 printf("CHECK %d %d %08x %d %d %d\n",arena+1,gametic,hash,leader,score[leader],net_mask);
}
#endif
static int room_loop(int test_limit){
 int end=0,sync=1,total=0;
 music_pause(1);
 room_start(net_map);
 for(;;){
  room_scan();if(pressed&START)break;
#ifndef GEKKO
  if(test_limit)pad[0]=(Move){10,20,me?28:-35,1};
#endif
  int r=receive(gametic,NULL);
  if(r<0)return 5;
  if(r==2){
   music_pause(1);room_start(net_map);end=0;sync=1;
  }
  // Catch up from the current round's first tick without replaying old SFX.
  // Limit each batch to keep the pad and network responsive.
  Move moves[8];
  unsigned then=DG_GetTicksMs();
  for(int i=0;i<256&&!end&&next_move(gametic,moves);i++){
   silent_replay=sync||net_live-gametic>10;
   end=step(moves);
   silent_replay=0;
#ifndef GEKKO
   if(test_limit){
    trace_tick();
    if(++total>=test_limit){printf("END %d %d\n",me,total);return 0;}
   }
#endif
   if((i&15)==15 && DG_GetTicksMs()-then>=24)break;
  }
  if(sync && (end || ((net_mask&(1<<me)) && net_live-gametic<=10))){
   sync=0;music_play(SONG_MATCH);
  }
  if(test_limit){
   if(gametic%10==0 && gametic)frame(end?2:0);
   DG_SleepMs(2);continue;
  }
  if(sync){
   sky();rect(20,68,280,72,INK);
   text(38,77,1,GOLD,"JOINING   %s",arenas[arena]);
   text(38,99,1,ICE,"SYNC  %05d / %05d",gametic,net_live);
   text(38,119,1,WHITE,"START OPTIONS");room_present();
  }else frame(end?2:held&Y?1:0);
 }
 return 0;
}
