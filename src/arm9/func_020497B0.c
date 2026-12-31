#include "types.h"
#include "arm9_ca.h"

extern s16 g_arm9_0214B048[];

s32 func_arm9_020497B0(u8 *p, s32 x)
{
    if (x <= -0x7ff8) {
        x = *(s16 *)(p + (x + 0x7fff) * 2 + 0x5c);
    } else if (x <= -0x7ff8 + 0x41) {
        x = g_arm9_0214B048[x + 0x7ff7];
    }
    return x;
}
