#ifndef PIT_H
#define PIT_H
#include "doomgeneric.h"
typedef struct{signed char x,y,t,b;} Move;
enum {A=1,B=2,X=4,Y=8,START=16,UP=32,DOWN=64,LEFT=128,RIGHT=256};
extern Move pad[8];extern int pressed,held,ip[4],me,humans;
void init(void);void scan(void);void show(void);void finish(void);
extern int net_map,net_live,net_mask;
int next_move(int tick,Move*m);
extern int silent_replay;
int connectgame(void);int receive(int tick,Move*);void leave(void);
void quiet(void);
#endif
