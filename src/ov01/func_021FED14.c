#include "types.h"

extern u8 g_ov01_0221AA4C[];
extern u8 g_ov01_0221AA84[];
extern u8 g_ov01_0221AC40[];
extern u8 g_ov01_0221AC78[];

s32 func_ov01_021FED14(u32 a, s32 b)
{
    u32 off;

    if (a >= 5) {
        return 1;
    }
    if (b == 0) {
        off = a * 0x64;
        if (*(u32 *)(g_ov01_0221AA4C + off) & 1) {
            return g_ov01_0221AA84[off];
        }
        return 1;
    }
    off = a * 0x64;
    if (*(u32 *)(g_ov01_0221AC40 + off) & 1) {
        return g_ov01_0221AC78[off];
    }
    return 1;
}
