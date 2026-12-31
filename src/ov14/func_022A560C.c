#include "types.h"
#include "ov14_z.h"

void func_ov14_022A560C(u8 a, u8 b)
{
    u8 *p = (u8 *)sub_02082320(&g_022A5BA0, 0x110);
    *(void **)(p + 0x10) = (void *)sub_022a5ac0;
    *(s32 *)(p + 0x24) = 0;
    *(u16 *)(p + 0x1c) = 0;
    *(u16 *)(p + 0x1e) = 0;
    p[0x20] = a;
    p[0x21] = b;
    *(s8 *)(p + 0x38) = -1;
    p[0x39] = 0xff;
    p[0x3a] = 0xff;
    *(s32 *)(p + 0x3c) = -1;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x2c) = 1;
    *(s32 *)(p + 0x30) = 0;
    *(s32 *)(p + 0x34) = 0;
    sub_022a57d0(p);
    g_022A7548 = sub_020824b8(p);
}
