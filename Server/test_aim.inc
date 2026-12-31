#include <assert.h>
#include <stdlib.h>
static int axis(int a,int max){int n=abs(a)-17;return n<=0?0:(a<0?-1:1)*(n>60?60:n)*max/60;}
#include "aim.h"
int main(void){
 int p=0;
 for(int x=-128;x<=127;x++)assert(aim(x,97,17,&p)==axis(x,97));
 for(int z=21;z<=49;z+=4)for(int i=-1;i<=1;i+=2){
 p=0;assert(!aim(i*127,97,z,&p));assert(!aim(0,97,z,&p));
 assert(!aim(i*z,97,z,&p));assert(!aim(i*77,97,z,&p));
 assert(aim(i*77,97,z,&p)==97*i);assert(aim(i*77,42,z,&p)==42*i);
 assert(!aim(0,97,z,&p));}
}
