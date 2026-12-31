// Dolphin-only build. Use a read transaction for the SP1 ID instead of EXI_READWRITE.
// The driver still checks the actual returned BBA ID. GPL-3.0-only.
#ifdef GEKKO
s32 __real_EXI_GetIDEx(s32,s32,u32*);
s32 __wrap_EXI_GetIDEx(s32 ch,s32 dev,u32 *id){
 if(ch!=0||dev!=2)return __real_EXI_GetIDEx(ch,dev,id);
 u32 reg=0;
 *id=0;
 if(!EXI_Select(0,2,EXI_SPEED1MHZ))return 0;
 int ok=EXI_ImmEx(0,&reg,2,EXI_WRITE)&&EXI_ImmEx(0,id,4,EXI_READ);
 return EXI_Deselect(0)&&ok;
}
#endif
