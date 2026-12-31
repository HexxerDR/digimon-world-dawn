#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02062370(s32);

extern void sub_0207edac(s16 *, s16 *, s32, s32);

void func_arm9_02045920(u8 *p)
{
    s16 a[2];
    s16 b[2];
    s32 i = func_arm9_02049800((s32)p);
    s32 j = func_arm9_02049800((s32)p);
    s32 k = func_arm9_02049800((s32)p);
    u8 *e;
    sub_0207edac(a, b, 0, 0);
    e = func_arm9_02062370(i);
    *(s16 *)(p + j * 2 + 0x5c) = *(s16 *)(e + 2) - a[1];
    *(s16 *)(p + k * 2 + 0x5c) = *(s16 *)(e + 6) - b[1];
}
