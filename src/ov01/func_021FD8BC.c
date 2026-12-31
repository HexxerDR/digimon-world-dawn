#include "types.h"

extern u8 g_ov01_0221AC18[];
extern u8 g_ov01_0221AA24[];

void func_ov01_021FD8BC(u32 idx, u32 bits, s32 sel)
{
    u8 *base;
    u8 *e;
    u32 f;

    if (idx >= 5) {
        return;
    }
    if (sel != 0) {
        base = g_ov01_0221AC18;
    } else {
        base = g_ov01_0221AA24;
    }
    e = base + idx * 0x64;
    f = *(u32 *)(e + 0x28);
    if (f & 1) {
        *(u32 *)(e + 0x28) = f | bits;
    }
}
