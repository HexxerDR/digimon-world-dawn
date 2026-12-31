#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_02053ABC[];
extern void sub_0203e8ec(s32, s16);

void func_arm9_020452C8(void)
{
    u8 *p = sub_02082320(g_arm9_02053ABC, 0x118);
    sub_0203e8ec(-0x7fe6, 0);
    sub_0203e8ec(-0x7fe5, 0);
    *(s32 *)(p + 0x1c) = 0;
    *(s32 *)(p + 0x20) = 0;
}
