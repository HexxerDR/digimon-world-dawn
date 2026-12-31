#include "types.h"

extern u8 g_ov01_0221AA4C[];
extern u8 g_ov01_0221AC40[];

void func_ov01_021FDAA0(u32 a, s32 b, s32 c)
{
    if (c == 0) {
        if (b != 0) {
            *(u32 *)(g_ov01_0221AA4C + a * 0x64) |= 0x20;
        } else {
            *(u32 *)(g_ov01_0221AA4C + a * 0x64) &= ~0x20;
        }
    } else {
        if (b != 0) {
            *(u32 *)(g_ov01_0221AC40 + a * 0x64) |= 0x20;
        } else {
            *(u32 *)(g_ov01_0221AC40 + a * 0x64) &= ~0x20;
        }
    }
}
