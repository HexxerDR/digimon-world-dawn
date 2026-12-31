#include "types.h"

typedef struct {
    u8 pad0[0x2c];
    s32 w2c;
} S020DB724;

extern S020DB724 g_arm9_021F81E0;

s16 func_arm9_020DB724(u32 mask)
{
    s16 i;
    u16 n;
    s16 last;
    s16 j;
    u32 m;
    u32 pick;
    s32 seed;

    last = 0;
    n = last;
    i = n;
    for (; i < 16; i++) {
        if (mask & (1 << i)) {
            last = i + 1;
            n++;
        }
    }
    if (n <= 1) {
        return last;
    }
    seed = g_arm9_021F81E0.w2c * 0x10dcd + 0x3039;
    g_arm9_021F81E0.w2c = seed;
    pick = (u32)(n * (seed & 0xff)) << 8 >> 16;
    j = 0;
    m = mask;
    for (j = 0; j < 16; j++) {
        if (m & 1) {
            if (pick == 0) {
                return j + 1;
            }
            pick = (u16)(pick - 1);
        }
        m = (u16)(m >> 1);
    }
    return 0;
}
