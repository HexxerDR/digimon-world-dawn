#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214AFF8[];

s32 func_arm9_02049800(void);
s32 func_arm9_02049880(s32);
u8 *func_arm9_0203E7B4(u8);

void func_arm9_0203EDBC(s32 a)
{
    s32 f;
    s32 r;
    u8 *p;
    f = func_arm9_02049800();
    r = func_arm9_02049880(a);
    p = func_arm9_0203E7B4((u8)f);
    *(s32 *)(p + 0x18) = r + *(s32 *)(g_arm9_0214AFF8 + 0x1c);
}
