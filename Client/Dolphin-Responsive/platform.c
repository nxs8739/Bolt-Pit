// GPL-3.0-only
#include "pit_audio.h"
#include "pit.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#ifdef GEKKO
#include <gccore.h>
#include <ogc/lwp_watchdog.h>
#include <network.h>
static GXRModeObj*v;static unsigned *fb[2];static int idx;
// Interrupt owns playback. Rotate three aligned buffers so DMA never
// reads a block while the mixer writes it.
static int16_t pcm[3][512] __attribute__((aligned(32)));
static unsigned block;
unsigned audio_lock(void){return IRQ_Disable();}
void audio_unlock(unsigned state){IRQ_Restore(state);}
static void next_block(void){
 block=(block+1)%3;
 sound_mix(pcm[block],256);
 DCFlushRange(pcm[block],sizeof pcm[block]);
 AUDIO_InitDMA((u32)pcm[block],sizeof pcm[block]);
}
uint32_t DG_GetTicksMs(void){return ticks_to_millisecs(gettime());}
void init(void){
 VIDEO_Init();PAD_Init();v=VIDEO_GetPreferredMode(NULL);VIDEO_Configure(v);
 for(int i=0;i<2;i++)fb[i]=SYS_AllocateFramebuffer(v);
 VIDEO_SetNextFramebuffer(fb[0]);VIDEO_SetBlack(FALSE);VIDEO_Flush();VIDEO_WaitVSync();VIDEO_WaitVSync();
 AUDIO_Init(NULL);AUDIO_SetDSPSampleRate(AI_SAMPLERATE_32KHZ);
 DCFlushRange(pcm,sizeof pcm);
 AUDIO_StopDMA();
 AUDIO_RegisterDMACallback(next_block);
 AUDIO_InitDMA((u32)pcm[0],sizeof pcm[0]);
 AUDIO_StartDMA();
}
void finish(void){AUDIO_RegisterDMACallback(NULL);AUDIO_StopDMA();}
static int axis(int a,int max){int n=abs(a)-17;return n<=0?0:(a<0?-1:1)*(n>60?60:n)*max/60;}
#include "aim.h"
int aim_zone=17;
static int previous[2];
void scan(void){
 PAD_ScanPads();
 for(int i=0;i<2;i++){
  int b=PAD_ButtonsHeld(i),x=PAD_StickX(i),y=PAD_StickY(i),k=0;
  if(b&PAD_BUTTON_A)k|=A;if(b&PAD_BUTTON_B)k|=B;if(b&PAD_BUTTON_X)k|=X;if(b&(PAD_BUTTON_Y|PAD_TRIGGER_Z))k|=Y;
  if(b&PAD_BUTTON_START)k|=START;if(b&PAD_BUTTON_UP||y>50)k|=UP;if(b&PAD_BUTTON_DOWN||y< -50)k|=DOWN;
  if(b&PAD_BUTTON_LEFT||x< -50)k|=LEFT;if(b&PAD_BUTTON_RIGHT||x>50)k|=RIGHT;
  if(!i){pressed=k&~held;held=k;}
  pad[i]=(Move){axis(x,40),axis(y,48),aim(PAD_SubStickX(i),PAD_TriggerL(i)>50?42:97,aim_zone,&previous[i]),(k&7)|((b&PAD_TRIGGER_R||PAD_TriggerR(i)>50)?1:0)};
 }
}
// A pending display flip must finish before the old buffer can be reused.
int poll_room;
static unsigned flip_at;
static int queued;
int flip_pending(void){
 if(queued && VIDEO_GetRetraceCount()!=flip_at)queued=0;
 return queued;
}
void finish_flip(void){
 if(flip_pending())VIDEO_WaitVSync();
 queued=0;
}
void show(void){
 finish_flip();
 unsigned *p=fb[idx^=1];int w=v->fbWidth/2,h=v->xfbHeight;
 // Duplicate output rows need no second RGB conversion.
 int lastrow=-1;
 for(int y=0;y<h;y++){
  int row=y*200/h;
  if(row==lastrow){memcpy(p+w*y,p+w*(y-1),w*sizeof *p);continue;}
  lastrow=row;
  for(int x=0;x<w;x++){
  unsigned a=DG_ScreenBuffer[row*320+(w==320?x:x*320/w)];int r=a>>16,g=a>>8&255,b=a&255;
  unsigned l=16+((66*r+129*g+25*b+128)>>8),u=128+((-38*r-74*g+112*b+128)>>8),z=128+((112*r-94*g-18*b+128)>>8);
  p[y*w+x]=l<<24|u<<16|l<<8|z;
  }
 }
 DCFlushRange(p,w*h*4);VIDEO_SetNextFramebuffer(p);VIDEO_Flush();
 if(poll_room){flip_at=VIDEO_GetRetraceCount();queued=1;}
 else VIDEO_WaitVSync();
}
#else
#include <arpa/inet.h>
#define net_socket socket
#define net_sendto sendto
#define net_recvfrom recvfrom
#define net_close close
#include <time.h>
uint32_t DG_GetTicksMs(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1000u+t.tv_nsec/1000000;}
#ifdef HEADLESS
unsigned audio_lock(void){return 0;} void audio_unlock(unsigned s){(void)s;}
void init(void){}void scan(void){}void finish(void){}void show(void){}
#else
#include <SDL2/SDL.h>
static SDL_Renderer*r;static SDL_Texture*t;static SDL_AudioDeviceID audio;
unsigned audio_lock(void){if(audio)SDL_LockAudioDevice(audio);return 0;}
void audio_unlock(unsigned state){(void)state;if(audio)SDL_UnlockAudioDevice(audio);}
static void render_audio(void *userdata,Uint8 *stream,int len){
 (void)userdata;sound_mix((int16_t*)stream,len/4);
}
void init(void){
 SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO);
 SDL_Window*w=SDL_CreateWindow("Bolt Pit",100,100,800,600,SDL_WINDOW_RESIZABLE);
 r=SDL_CreateRenderer(w,-1,0);t=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGB888,SDL_TEXTUREACCESS_STREAMING,320,200);
 if(!t){puts(SDL_GetError());exit(1);}
 SDL_AudioSpec spec={.freq=32000,.format=AUDIO_S16SYS,.channels=2,.samples=256,.callback=render_audio};
 audio=SDL_OpenAudioDevice(NULL,0,&spec,NULL,0);if(audio)SDL_PauseAudioDevice(audio,0);
}
void finish(void){SDL_Quit();}
#define K(a) k[SDL_SCANCODE_##a]
void scan(void){
 SDL_Event e;while(SDL_PollEvent(&e))if(e.type==SDL_QUIT)exit(0);
 const Uint8*k=SDL_GetKeyboardState(NULL);
 int b=K(RETURN)|K(BACKSPACE)*2|K(Q)*4|K(TAB)*8|K(ESCAPE)*16|K(UP)*32|K(DOWN)*64|K(LEFT)*128|K(RIGHT)*256;
 pressed=b&~held;held=b;
 pad[0]=(Move){40*(K(D)-K(A)),46*(K(W)-K(S)),(K(E)-K(Z))*(K(LSHIFT)?34:72),(b&7)|K(SPACE)|K(F)*2};
 pad[1]=(Move){40*(K(L)-K(J)),46*(K(I)-K(K)),72*(K(RIGHT)-K(LEFT)),K(RCTRL)|K(RSHIFT)*4|K(U)*2};
}
void show(void){SDL_UpdateTexture(t,NULL,DG_ScreenBuffer,1280);SDL_RenderCopy(r,t,NULL,NULL);SDL_RenderPresent(r);SDL_Delay(12);}
#endif
#endif
void DG_Init(void){}void DG_DrawFrame(void){}void DG_SetWindowTitle(const char*s){}void DG_SleepMs(uint32_t m){usleep(1000*m);}int DG_GetKey(int*p,unsigned char*k){return 0;}
// BP4. Multi-byte fields use network order. A tick holds a human bitmask
// and eight groups of four signed byte inputs. No engine structs on wire.
static struct sockaddr_in dst;
static int fd=-1, tags[512], seqno;
static unsigned char key[8], masks[512];
static Move commands[512][8];
static uint32_t last, heard, epoch;
#ifdef GEKKO
// When many ticks are repeated per response, reduce routine requests.
// Keep a short path for presses, releases and changes of direction.
static uint32_t busy_since;
static int busy;
static Move sent;
static int edge(int x,int y){return (x>0)!=(y>0)||(x<0)!=(y<0);}
static int send_due(uint32_t now){
 if(now-last<16)return 0;
 if(!busy || now-busy_since>=700 || now-last>=30)return 1;
 Move m=pad[0];
 return m.b!=sent.b || edge(m.x,sent.x) || edge(m.y,sent.y) || edge(m.t,sent.t);
}
#endif
int net_map, net_live, net_mask;
static uint32_t get32(const unsigned char *b){
 return ((uint32_t)b[0]<<24)|((uint32_t)b[1]<<16)|(b[2]<<8)|b[3];
}
static void sendmove(int tick,int quit){
 unsigned char msg[24]={'B','P','4',quit?'X':'I'};
 memcpy(msg+4,key,8);
 for(int i=0;i<4;i++)msg[12+i]=epoch>>(24-i*8);
 msg[16]=tick>>8;msg[17]=tick;
 seqno=(seqno+1)&65535;
 msg[18]=seqno>>8;msg[19]=seqno;
 if(epoch && net_live-tick<=10){
  msg[20]=pad[0].x;msg[21]=pad[0].y;msg[22]=pad[0].t;msg[23]=pad[0].b&7;
 }
 net_sendto(fd,msg,sizeof msg,0,(struct sockaddr*)&dst,sizeof dst);
}
void leave(void){
 if(fd>=0){sendmove(0,1);net_close(fd);fd=-1;}
}
int receive(int tick,Move*m){
 uint32_t now=DG_GetTicksMs();
#ifdef GEKKO
 if(poll_room){
  if(m && send_due(now)){sent=pad[0];last=now;sendmove(tick,0);}
 }else
#endif
 if(now-last>=16){last=now;sendmove(tick,0);}
 for(int i=0;i<16;i++){
  struct sockaddr_in src={0};socklen_t len=sizeof src;unsigned char b[1100];
  int n=net_recvfrom(fd,b,sizeof b,MSG_DONTWAIT,(struct sockaddr*)&src,&len);
  if(n<0)break;
  if(n<12||src.sin_addr.s_addr!=dst.sin_addr.s_addr||src.sin_port!=dst.sin_port||memcmp(b,"BP4",3))continue;
  if(b[3]=='C' && n==12 && !epoch){memcpy(key,b+4,8);continue;}
  if(memcmp(b+4,key,8))continue;
  if(b[3]=='F' && n==12 && !epoch)return -2;
  if(b[3]=='R' && n==22 && get32(b+12)==epoch && get32(b+16) && b[20]<8 && b[21]>=1 && b[21]<=5){
   epoch=get32(b+16);me=b[20];net_map=b[21]-1;
   net_live=net_mask=0;memset(tags,255,sizeof tags);
   heard=now;last=now-20;return 2;
  }
  if(!epoch||b[3]!='T'||n<23||get32(b+12)!=epoch||b[16]!=me||b[17]!=net_map+1)continue;
  int live=b[18]*256+b[19],pos=b[20]*256+b[21],num=b[22];
  if(live>21000||num>32||pos+num>live||n!=23+33*num)continue;
#ifdef GEKKO
  if(poll_room && num>=4 && num<32){busy=1;busy_since=now;}
#endif
  if(live>net_live)net_live=live;
  heard=now;
  for(int j=0;j<num;j++){
   int q=pos+j;if(q<tick||q>=tick+512)continue;
   int slot=q%512;
   tags[slot]=q;masks[slot]=b[23+33*j];
   memcpy(commands[slot],b+24+33*j,32);
  }
 }
 if(now-heard>6000)return -1;
 return 0;
}
int next_move(int tick,Move*m){
 int slot=tick%512;
 if(tags[slot]!=tick)return 0;
 net_mask=masks[slot];memcpy(m,commands[slot],32);return 1;
}
int connectgame(void){
#ifdef GEKKO
 busy=0;sent=(Move){0};
 int rc=if_config(NULL,NULL,NULL,1);
 if(rc==-1)return -3;
 if(rc<0||!net_gethostip())return -4;
 dst.sin_len=sizeof dst;
#endif
 dst.sin_family=AF_INET;dst.sin_port=htons(46464);dst.sin_addr.s_addr=htonl(((unsigned)ip[0]<<24)|(ip[1]<<16)|(ip[2]<<8)|ip[3]);
 fd=net_socket(AF_INET,SOCK_DGRAM,0);if(fd<0)return -5;
 memset(key,0,8);epoch=seqno=0;heard=DG_GetTicksMs();last=heard-20;
 for(;;){int r=receive(0,NULL);if(r)return r==2?1:r;scan();if(pressed&B)return 0;DG_SleepMs(8);}
}
#ifdef GEKKO
unsigned arena_free(void){return SYS_GetArena1Size();}
#endif
#include "dolphin.inc"
