#include <string.h>
#include "w_file.h"
extern unsigned char wadstart[],wadend[];
extern wad_file_class_t stdc_wad_file;
static wad_file_t* op(char*p){static wad_file_t w;w.file_class=&stdc_wad_file;w.length=wadend-wadstart;return &w;}
static void cl(wad_file_t*w){}
static size_t rd(wad_file_t*w,unsigned o,void*p,size_t n){if(o+n>w->length)return 0;memcpy(p,wadstart+o,n);return n;}
wad_file_class_t stdc_wad_file={op,cl,rd};
