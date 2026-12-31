#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_02049800(s32);
extern u16 sub_02082090(u16);

void func_arm9_0203EE40(s32 p)
{
    u16 a;
    s32 i;
    u16 v;
    a = (u16)func_arm9_02049800(p);
    i = func_arm9_02049800(p);
    v = sub_02082090(a);
    *(u16 *)((u8 *)p + i * 2 + 0x5c) = v;
}
