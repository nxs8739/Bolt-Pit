// Bolt Pit recovery build, GPL-3.0-only
#include "pit_audio.h"
#include "pit.h"
#include "font.h"
#include "doomstat.h"
#include "p_local.h"
#include "r_main.h"
#include "g_game.h"
#include "i_video.h"
#include "w_wad.h"
#include "z_zone.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
extern byte consistancy[8][BACKUPTICS];
Move pad[8];int pressed,held,ip[]={163,245,222,210},me,humans;
static int score[8],wait[8],last[8],count=4,split,leader,online;
int silent_replay;
static int previous_mask;
static int human_slot(int i){return online ? (net_mask>>i)&1 : i<humans;}
static const char *const arenas[]={"NATURAL STATION","TECH TEST","TEMPLE OF AMMON","DETACHED GROUNDS","REFINERY"};
enum { ARENA_COUNT=sizeof arenas/sizeof arenas[0] };
static int arena;
static int minutes=3,fragLimit=10;
static int expired(void){return gametic>=minutes*2100 || score[leader]>=fragLimit;}
static int seconds_left(void){return (minutes*2100-gametic+34)/35;}
#define S DG_ScreenBuffer
#define GOLD 0xffad25
#define INK 0x081420
#define ICE 0x75fbea
#define WHITE 0xfff4db
void rect(int x,int y,int w,int h,unsigned c){
 for(int j=y;j<y+h&&j<200;j++)for(int i=x;i<x+w&&i<320;i++)if(i>=0&&j>=0)S[j*320+i]=c;
}
void text(int x,int y,int z,unsigned c,const char*fmt,...){
 char s[96];va_list v;va_start(v,fmt);vsnprintf(s,96,fmt,v);va_end(v);
 for(char*p=s;*p;p++,x+=7*z)if(*p>=32&&*p<=126)for(int j=0;j<12;j++)for(int i=0;i<8;i++)if(font[*p-32][j]&(1<<i))rect(x+i*z,y+j*z,z,z,c);
}
static int focus[8],noticed[8];
void start(void){
 memset(focus,0,sizeof focus);memset(noticed,0,sizeof noticed);
 memset(players,0,sizeof players);memset(wait,0,sizeof wait);memset(last,0,sizeof last);
 memset(score,0,sizeof score);memset(consistancy,0,sizeof consistancy);
 gametic=leader=0;consoleplayer=displayplayer=me;ticdup=1;deathmatch=2;netgame=true;
 for(int i=0;i<8;i++)playeringame[i]=i<count;
 G_InitNew(sk_medium,1,arena+1);singletics=true;
 sound_begin(split);
}
int step(Move*m){
 if(online && previous_mask!=net_mask){
  for(int i=0;i<8;i++)if((previous_mask^net_mask)&(1<<i)){
   memset(players[i].frags,0,sizeof players[i].frags);
   last[i]=focus[i]=noticed[i]=0;
  }
  previous_mask=net_mask;
 }
 static ticcmd_t cmd[8];memset(cmd,0,sizeof cmd);
 for(int i=0;i<count;i++){
  player_t*p=players+i;ticcmd_t*c=cmd+i;
  c->consistancy=consistancy[i][gametic%BACKUPTICS];
  p->ammo[am_clip]=200;p->ammo[am_shell]=50;
  if(p->health<=0){focus[i]=0;if(++wait[i]>45)c->buttons=2;continue;}
  wait[i]=0;
  if(human_slot(i)){
   c->forwardmove=m[i].y;c->sidemove=m[i].x;c->angleturn=-16*m[i].t;c->buttons=m[i].b&3;
   if((m[i].b&4)&&!(last[i]&4))c->buttons|=4|((p->readyweapon==wp_shotgun?wp_chaingun:wp_shotgun)<<3);
   last[i]=m[i].b;
  }else{
   mobj_t*a=p->mo,*b=NULL;int best=1900,k=gametic+83*i;
   for(int j=0;j<count;j++)if(j!=i&&players[j].health>0){
    mobj_t*o=players[j].mo;int d=P_AproxDistance(o->x-a->x,o->y-a->y)>>16;
    if(d<best&&P_CheckSight(a,o)){b=o;best=d;}
   }
   int target=b?(int)(b->player-players)+1:0;
   if(focus[i]!=target){focus[i]=target;noticed[i]=gametic;}
   int turn=b?(int32_t)(R_PointToAngle2(a->x,a->y,b->x,b->y)-a->angle)>>16:(k%90<32?930:0);
   // Deterministic aim error changes every half second, without touching combat RNG.
   if(b)turn+=(((k/18*37+i*17)%11)-5)*170;
   c->angleturn=turn>760?760:turn< -760?-760:turn;
   c->forwardmove=best>300?18:best<125?-8:2;c->sidemove=k%105<50?9:-9;
   if(b&&abs(turn)<1200&&gametic-noticed[i]>=20&&k%(82+(count>4?16:0))<8&&gametic>105)c->buttons=1;
   else if(!b&&k%32==0)c->buttons=2;
  }
 }
 netcmds=cmd;G_Ticker();gametic++;
 for(int i=0;i<count;i++){
  score[i]=0;for(int j=0;j<count;j++)score[i]+=players[i].frags[j]*(i==j?-1:1);
 }
 leader=0;for(int i=1;i<count;i++)if(score[i]>score[leader])leader=i;
 return expired();
}
void room_present(void),room_scan(void),room_leave(void);
void frame(int board){
 static unsigned buf[64000];
 for(int j=0;j<=split;j++){
  int i=me+j;displayplayer=i;R_RenderPlayerView(players+i);I_FinishUpdate();
  if(split)for(int y=0;y<100;y++)for(int x=0;x<208;x++)buf[(100*j+y)*320+x+56]=S[(15+y*181/100)*320+x*320/208];
 }
 if(split)memcpy(S,buf,sizeof buf);
 for(int j=0;j<=split;j++){
  int i=me+j,y=split?j*100:0,cy=split?y+47:100;player_t*p=players+i;
  if(split){rect(0,y,56,100,INK);rect(264,y,56,100,INK);rect(0,y,320,2,j?GOLD:ICE);}
  rect(10,y+10,46,29,INK);text(14,y+12,1,ICE,"P%d %02d",i+1,score[i]);text(14,y+25,1,p->health>30?WHITE:GOLD,"HP %d",p->health);
  int x=split?265:247;rect(x,y+10,63,29,INK);text(x+3,y+12,1,GOLD,p->readyweapon==wp_shotgun?"SHOT":"AUTO");text(x+3,y+25,1,WHITE,"%d:%02d",seconds_left()/60,seconds_left()%60);
  if(!p->health){rect(111,cy-7,98,15,INK);text(125,cy-6,1,GOLD,"RESPAWNING");}
  else{rect(154,cy,4,1,ICE);rect(163,cy,4,1,ICE);rect(160,cy-6,1,4,ICE);rect(160,cy+3,1,4,ICE);}
 }
 if(board){rect(64,16,192,167,INK);text(79,23,2,GOLD,board==2?"FINAL SCORE":"STANDINGS");
 for(int i=0;i<count;i++)text(84,50+i*14,1,i==leader?GOLD:WHITE,"%s %d      %02d",human_slot(i)?"PLAYER":"BOT   ",i+1,score[i]);
 if(board==1)text(85,166,1,ICE,"GOAL  %d FRAGS",fragLimit);
 if(board==2)text(82,166,1,ICE,online?"NEXT MAP SOON":"A / START    MAIN MENU");}
#ifdef PIT_DIAG
 extern unsigned arena_free(void);
 static unsigned low=~0u;
 unsigned freezone=Z_FreeMemory()/1024;
 if(freezone<low)low=freezone;
 rect(38,179,244,14,INK);
 text(42,180,1,ICE,"KIB ARENA %u  ZONE %u LOW %u",arena_free()/1024,freezone,low);
#endif
 room_present();
}
static void sky(void){
 for(int y=0;y<200;y++)rect(0,y,320,1,y<145?0x141832+0x010000*y:INK);
 for(int y=-43;y<=43;y++)if(y<8||y%6>1)for(int x=-43;x<=43;x++)if(x*x+y*y<1850)S[(74+y)*320+237+x]=0xffec75-(y+43)*0x101;
 for(int x=0;x<320;x+=13){int h=x*37%40+13;rect(x,150-h,14,h,0x221f35);for(int y=158-h;y<144;y+=9)rect(x+3,y,3,2,GOLD);}
 for(int i=0;i<3;i++){int x=174+i*48,y=i==1?94:60;rect(x,y,9,90,INK);rect(x+2,y,2,89,0x463145);rect(x,y+6,9,3,0xb63322);}
 // Split the solid footer to keep the v0.3.3 code layout stable.
 rect(0,197,320,3,INK);rect(0,150,320,47,INK);
}
#ifdef GEKKO
#define HINT "D-PAD  SELECT       A  CONFIRM"
#define HELP "LEFT/RIGHT  CHANGE     B  BACK"
#else
#define HINT "ARROWS  SELECT     ENTER  CONFIRM"
#define HELP "LEFT/RIGHT  CHANGE    BACKSPACE  BACK"
#endif
static void menu(int s){
 sky();
 text(20,13,1,ICE,"BEANZ    /    V0.3.3   DOLPHIN");
 text(19,33,3,INK,"BOLT PIT");text(19,30,3,WHITE,"BOLT");text(124,30,3,GOLD,"PIT");
 const char*names[]={"SOLO VS BOTS","SPLIT SCREEN","JOIN SERVER","EXIT"};
 for(int i=0;i<4;i++){
  int y=76+i*21;
  rect(18,y,141,18,s==i?GOLD:INK);
  text(25,y+3,1,s==i?INK:WHITE,"%c %s",s==i?'>':' ',names[i]);
 }
 rect(18,171,284,1,0x374155);
 text(20,177,1,WHITE,HINT);
}
static void defaults(void){
 arena=0;count=4;minutes=10;fragLimit=20;
}
static void setup_screen(int row){
 sky();
 rect(18,14,284,22,INK);
 text(26,14,2,WHITE,"MATCH SETUP");
 text(207,20,1,ICE,split?"SPLIT SCREEN":"SOLO VS BOTS");
 rect(18,36,284,2,GOLD);
 rect(18,40,284,20,row==-1?GOLD:INK);
 text(25,44,1,row==-1?INK:WHITE,"%c MAP %02d",row==-1?'>':' ',arena+1);
 text(151,44,1,row==-1?INK:ICE,"<                 >");
 text(217-7*strlen(arenas[arena])/2,44,1,row==-1?INK:WHITE,"%s",arenas[arena]);
 const char*labels[]={"FIGHTERS","TIME LIMIT","FRAG LIMIT","START MATCH"};
 for(int i=0;i<4;i++){
  int y=62+i*22+(i==3?17:0);
  unsigned fg=row==i?INK:WHITE;
  rect(18,y,284,20,row==i?GOLD:INK);
  text(i==3?112:25,y+4,1,fg,"%c %s",row==i?'>':' ',labels[i]);
  if(i==3)break;
  text(191,y+4,1,row==i?INK:ICE,"<           >");
  if(i==1)text(214,y+4,1,fg,"%2d MIN",minutes);
  else text(229,y+4,1,fg,"%2d",i==0?count:fragLimit);
 }
 rect(18,128,284,15,INK);
 text(27,129,1,ICE,"%d HUMAN%s  +  %d BOT%s",humans,humans==1?"":"S",count-humans,count-humans==1?"":"S");
 text(20,177,1,WHITE,HELP);
}
static void change(int row,int dir){
 if(row==-1)arena=(arena+dir+ARENA_COUNT)%ARENA_COUNT;
 if(row==0)count=2+(count-2+dir+7)%7;
 if(row==1)minutes=1+(minutes-1+dir+10)%10;
 if(row==2)fragLimit=5*(1+(fragLimit/5-1+dir+10)%10);
}
static int setup_local(void){
 defaults();
 int row=-1;
 for(;;){
  setup_screen(row);show();scan();
  if(pressed&B){defaults();return 0;}
  if(pressed&START)return 1;
  if(pressed&A){if(row==3)return 1;row++;}
  else if(pressed&(UP|DOWN))row=(row+1+(pressed&UP?4:1))%5-1;
  else if(pressed&(LEFT|RIGHT))change(row,pressed&LEFT?-1:1);
 }
}
#include "room.inc"
int main(int argc,char**argv){
#ifdef HEADLESS
 FILE *answers=NULL;
 if(argc==2 && !strcmp(argv[1],"--referee")){
  answers=fdopen(dup(1),"wb");
  if(!answers || dup2(2,1)<0)return 7;
 }
#endif
 char*av[]={"BoltPit","-iwad","freedm.wad","-warp","1","-nosound","-mb","4","-deathmatch","-solo-net","-nogui",NULL};
 init();doomgeneric_Create(11,av);I_SetPalette(W_CacheLumpName("PLAYPAL",PU_CACHE));
#ifdef HEADLESS
 if(answers)return referee_loop(answers);
#endif
#ifndef GEKKO
 if(getenv("MAPTEST")){
  for(split=0;split<=1;split++){
   humans=1+split;defaults();change(-1,-1);
   if(arena!=4)return 21;
   for(int k=0;k<5;k++){
    change(-1,1);count=8;minutes=10;fragLimit=50;start();
    if(gamemap!=k+1||arena!=k)return 22;
    int low=99999;
    do{
     for(int h=0;h<humans;h++)pad[h]=(Move){12,23,h?29:-31, gametic%67==0?2:gametic%103==0?4:1};
     int end=step(pad);
     if(gamestate!=GS_LEVEL||gamemap!=k+1)return 23;
     for(int i=0;i<8;i++)if(!players[i].mo)return 24;
     if(gametic%9==1||end){
      frame(end?2:0);
      int freeKB=Z_FreeMemory()/1024;if(freeKB<low)low=freeKB;
     }
     if(end)break;
    }while(gametic<21000);
    printf("PASS %s split=%d ticks=%d leader=%d low=%d KiB\n",arenas[k],split,gametic,score[leader],low);fflush(stdout);
   }
   defaults();if(arena!=0)return 25;
  }
  return 0;}
 if(getenv("RULETEST")){
  for(int i=0;i<2;i++){
   split=i;humans=i+1;defaults();
   if(count!=4||minutes!=10||fragLimit!=20)return 11;
   change(0,-1);change(0,-1);change(1,1);change(2,-1);change(2,-1);change(2,-1);
   if(count!=2||minutes!=1||fragLimit!=5)return 12;
   start();
   for(int t=1;t<=2100;t++)if(step(pad)!=(t==2100))return 13;
   if(seconds_left()!=0)return 14;
   defaults();change(0,-1);change(0,-1);change(0,-1);change(2,1);
   if(count!=8||fragLimit!=25)return 15;
   start();players[0].frags[1]=24;if(step(pad))return 16;
   players[0].frags[1]=25;if(!step(pad))return 17;
   defaults();start();if(seconds_left()!=600)return 18;
   gametic=20998;if(step(pad)||!step(pad))return 19;
   for(int n=0;n<10;n++){change(1,-1);change(2,1);}
   if(minutes!=10||fragLimit!=20)return 20;
   printf("PASS setup, limits, timer and defaults split=%d\n",i);
  }
  return 0;}
 if(getenv("SWITCHTEST")){
  extern gameaction_t gameaction;
  for(int n=0;n<3;n++){
   count=n==2?8:4;humans=n==1?2:1;split=n==1;start();
   mobj_t *a=players[0].mo;
   P_UnsetThingPosition(a);a->x=941*FRACUNIT;a->y=-292*FRACUNIT;a->angle=0;
   P_SetThingPosition(a);a->z=a->floorz=a->subsector->sector->floorheight;a->ceilingz=a->subsector->sector->ceilingheight;
   for(int i=0;i<180;i++){
    pad[0].b=i%6==1?2:0;step(pad);
    if(i==1)printf("Use action=%d level_exit=%d\n",gameaction,gameaction==ga_completed);
    if(gamestate!=GS_LEVEL){printf("LEFT ARENA tick=%d\n",i);return 4;}
    if(i%4==0)frame(0);
   }
   printf("PASS %d slots split=%d\n",count,split);
  }
  return 0;}
 if(getenv("PACE")){
 for(int playersN=4;playersN<=8;playersN+=4)for(int j=0;j<8;j++){
 count=playersN;humans=1;split=0;start();int deaths=0;
 for(int i=0;i<6300;i++){
 pad[0]=(Move){j==0?0:(i%95<50?12:-12),j?10+j:0,j?j*8-32:0,j>=4&&i%49<18};
 int end=step(pad);if(wait[0]==1)deaths++;if(end)break;}
 printf("PACE %d %d %.1f %d %d %d\n",count,j,gametic/35.,score[leader],score[0],deaths);}
 return 0;}

 if(getenv("NETTEST")){
 ip[0]=127;ip[1]=ip[2]=0;ip[3]=1;
 if(connectgame()!=1)return 3;
 int result=room_loop(atoi(getenv("NETTEST")));
 leave();return result;}
 if(getenv("TEST")){
 count=8;humans=2;split=1;start();
 for(int i=0;i<6300;i++){pad[0]=(Move){12,25,32,1};int end=step(pad);if(i%9==0)frame(0);if(end)break;}
 printf("TEST %d %d\n",gametic,score[leader]);return 0;}
#endif
 int s=0;
 music_play(SONG_MENU);
 for(;;){
  menu(s);show();scan();
  if(pressed&(UP|DOWN))s=(s+(pressed&UP?3:1))%4;
  if(!(pressed&(A|START)))continue;
  if(s==3)break;
  me=0;online=s==2;split=s==1;humans=split+1;
  if(!online && !setup_local())continue;
  if(online){
   int c=0,ok=0;
   for(;;){
    rect(20,55,280,115,INK);text(45,65,2,GOLD,"SERVER IPV4");
    for(int j=0;j<4;j++)text(42+j*61,99,2,c==j?ICE:WHITE,"%03d",ip[j]);
    text(40,133,1,WHITE,"UP/DOWN   X FOR 10   A JOIN   B BACK");show();scan();
    if(pressed&B)break;
    if(pressed&(LEFT|RIGHT))c=(c+(pressed&LEFT?3:1))%4;
    if(pressed&(UP|DOWN))ip[c]=(ip[c]+256+(pressed&UP?1:-1)*(held&X?10:1))%256;
    if(pressed&(A|START)){rect(20,55,280,115,INK);text(40,92,1,GOLD,"CONNECTING TO BP4   B BACK");show();ok=connectgame();break;}
   }
   if(ok==1)ok=room_loop(0);
   room_leave();quiet();defaults();online=0;me=0;
   if(ok){
    rect(20,55,280,115,INK);
    text(40,90,1,GOLD,ok==-3?"BBA INIT FAILED - CHECK SP1":ok==-4?"NO LOCAL IP - CHECK DHCP":ok==-5?"SOCKET OPEN FAILED":ok==-2?"SERVER FULL":"CONNECTION LOST");
    show();DG_SleepMs(3200);
   }
   music_play(SONG_MENU);continue;
  }
  start();music_play(SONG_MATCH);
  unsigned lasttime=DG_GetTicksMs(),acc=1000;int end=0;
  while(!end){
   scan();if(pressed&START){
    quiet();
    music_pause(1);
    do{
     rect(37,59,246,82,INK);text(116,64,2,GOLD,"PAUSED");
#ifdef GEKKO
     extern int aim_zone;
     text(80,93,1,ICE,"C-STICK DEADZONE < %2d >",aim_zone);
#endif
     text(76,118,1,WHITE,"A / START RESUME   B MENU");show();
     do{scan();DG_SleepMs(10);}while(!(pressed&(A|B|START
#ifdef GEKKO
      |LEFT|RIGHT
#endif
     )));
#ifdef GEKKO
     if((pressed&LEFT)&&aim_zone>17)aim_zone-=4;
     if((pressed&RIGHT)&&aim_zone<49)aim_zone+=4;
#endif
    }while(!(pressed&(A|B|START)));
    if(pressed&B)break;
    music_pause(0);
    lasttime=DG_GetTicksMs();
   }
   unsigned now=DG_GetTicksMs();acc+=(now-lasttime)*35;lasttime=now;if(acc>5000)acc=5000;
   while(acc>=1000&&!end){end=step(pad);acc-=1000;}
   // Let the winning shot and death finish on the scoreboard.
   frame(end?2:held&Y?1:0);
  }
  defaults();
  if(end)do{scan();DG_SleepMs(12);}while(!(pressed&(A|START|B)));
  quiet();
  music_play(SONG_MENU);
 }
 finish();return 0;
}
