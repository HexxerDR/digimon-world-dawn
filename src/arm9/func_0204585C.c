#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02062370(s32);

void func_arm9_0204585C(u8 *p)
{
    s32 a = func_arm9_02049800((s32)p);
    s32 b = func_arm9_02049800((s32)p);
    s32 c = func_arm9_02049800((s32)p);
    u8 *e = func_arm9_02062370(a);
    *(s16 *)(p + b * 2 + 0x5c) = *(s16 *)(e + 2);
    *(s16 *)(p + c * 2 + 0x5c) = *(s16 *)(e + 6);
}
