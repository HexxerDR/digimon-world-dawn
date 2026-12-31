#include "types.h"

extern u8 g_ov01_0221AA4C[];
extern u8 g_ov01_0221AA24[];
extern u8 g_ov01_0221AC40[];
extern u8 g_ov01_0221AC18[];

u8 *func_ov01_021FD930(u32 idx, s32 sel)
{
    if (idx >= 5) {
        return 0;
    }
    if (sel == 0) {
        if (*(u32 *)(g_ov01_0221AA4C + idx * 0x64) & 1) {
            return g_ov01_0221AA24 + idx * 0x64;
        }
        return 0;
    }
    if (*(u32 *)(g_ov01_0221AC40 + idx * 0x64) & 1) {
        return g_ov01_0221AC18 + idx * 0x64;
    }
    return 0;
}
