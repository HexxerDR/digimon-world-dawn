#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[8];
    s32 w8;
} G021699E8;

extern G021699E8 g_arm9_021699E8;

void func_arm9_02050C88(s16 a, s16 b)
{
    u8 *o = sub_02082320(g_arm9_02050D10, 0x104);
    *(s32 *)(o + 0x1c) = 0;
    *(s32 *)(o + 0x20) = 0;
    *(s16 *)(o + 0x26) = b;
    *(s16 *)(o + 0x2e) = a;
    g_arm9_021699E8.w8 = sub_020824b8(o);
}
