#include "types.h"

extern u8 g_ov01_0221AC18[];
extern u8 g_ov01_0221AA24[];

void func_ov01_021FD994(u32 idx, u16 a, u16 b, s32 sel)
{
    u8 *base;
    u8 *e;

    if (idx >= 5) {
        return;
    }
    if (sel != 0) {
        base = g_ov01_0221AC18;
    } else {
        base = g_ov01_0221AA24;
    }
    e = base + idx * 0x64;
    *(u16 *)(e + 0x32) = a;
    *(u16 *)(e + 0x30) = 0;
    *(u16 *)(e + 0x3c) = b;
    *(u16 *)(e + 0x3e) = 0;
    e[0x60] = 0;
}
