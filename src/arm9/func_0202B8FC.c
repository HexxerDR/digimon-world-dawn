#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02134A58[];

u8 *func_arm9_02082478(s32);

u8 *func_arm9_0202B8FC(s32 a, s32 b)
{
    u8 *p;
    u32 v;
    p = func_arm9_02082478(b);
    if (p == 0) {
        return 0;
    }
    v = *(p + a + 0x2c);
    if (v == 0xff) {
        return 0;
    }
    return g_arm9_02134A58 + v * 0xc;
}
