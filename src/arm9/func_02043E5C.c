#include "types.h"
#include "arm9_j.h"
extern s32 func_arm9_02049800(void); extern u32 sub_02080abc(void); extern void func_arm9_0203EC50(s32 *);
void func_arm9_02043E5C(s32 *p) { u32 a = (u32)func_arm9_02049800() << 16; u32 b = sub_02080abc(); if ((b & (a >> 16)) == 0) { p[6] -= 4; } func_arm9_0203EC50(p); }
