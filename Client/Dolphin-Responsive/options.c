// GPL-3.0-only. BP4 menu active only after connectgame returns success.
#include "pit.h"
extern void text(int,int,int,unsigned,const char*,...);
extern void rect(int,int,int,int,unsigned);
#ifdef GEKKO
extern int aim_zone;
#endif
static int open_menu,block_fire;
void room_leave(void){
 open_menu=block_fire=0;
 leave();
}
void room_scan(void){
 scan();
 if(open_menu){
  if(pressed&B){
   // Use the existing exit path on B.
   pressed|=START;
   return;
  }
#ifdef GEKKO
  if((pressed&LEFT)&&aim_zone>17)aim_zone-=4;
  if((pressed&RIGHT)&&aim_zone<49)aim_zone+=4;
#endif
  if(pressed&(START|A)){open_menu=0;block_fire=1;}
 }else if(pressed&START)open_menu=1;
 else{
  if(block_fire){
   if(!(pad[0].b&A))block_fire=0;
   pad[0].b&=~A;
  }
  return;
 }
 pad[0]=(Move){0};
 pressed&=~START;
}
void room_present(void){
 if(open_menu){
  rect(31,49,258,102,0x081420);
  rect(31,49,258,2,0xffad25);
  text(62,57,2,0xfff4db,"ONLINE OPTIONS");
  text(104,86,1,0xffad25,"MATCH STILL LIVE");
#ifdef GEKKO
  text(80,106,1,0x75fbea,"C-STICK DEADZONE < %2d >",aim_zone);
  text(62,130,1,0xfff4db,"A / START RESUME    B LEAVE");
#else
  text(51,116,1,0xfff4db,"ENTER / ESC RESUME   BKSP LEAVE");
#endif
 }
 show();
}
