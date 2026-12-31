#include "types.h"
#include "ov14_z.h"

void func_ov14_022A6B1C(s32 a, s32 b)
{
    u8 *p = (u8 *)sub_02082320(&g_022A6E9C, 0x110);
    *(void **)(p + 0x10) = (void *)func_ov14_022A6E0C;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x28) = 0;
    *(s32 *)(p + 0x34) = -1;
    *(s32 *)(p + 0x1c) = a;
    *(s32 *)(p + 0x20) = b;
    *(s8 *)(p + 0x30) = -1;
    p[0x31] = 0xff;
    p[0x32] = 0xff;
    *(s32 *)(p + 0x2c) = 1;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3c) = 0;
    *(s32 *)(p + 0x40) = -1;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4c) = 0;
    *(s32 *)(p + 0x50) = 0;
    ((void (*)(void *))sub_022a6c88)(p);
    g_022A7550 = sub_020824b8(p);
}
