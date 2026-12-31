#include "types.h"
#include "ov14_z.h"

void func_ov14_022A4CA0(s32 a)
{
    u8 *p = (u8 *)sub_02082320(&g_022A4F78, 0x110);
    *(void **)(p + 0x10) = (void *)func_ov14_022A4EE8;
    *(s32 *)(p + 0x1c) = 0;
    *(s32 *)(p + 0x20) = a;
    if (a == 0) {
        *(s32 *)(p + 0x20) = (s32)&g_02135A50;
    }
    *(s32 *)(p + 0x28) = -1;
    *(s32 *)(p + 0x24) = 0;
    p[0x2c] = 0xff;
    g_022A73C0 = -1;
    sub_022a4d4c(p);
    g_022A7540 = sub_020824b8(p);
}
