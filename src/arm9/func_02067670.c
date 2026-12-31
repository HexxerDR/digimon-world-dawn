#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_0217EA10[];
extern void sub_02067720(void);
extern u8 *sub_02082478_r(s32);

void func_arm9_02067670(s32 a, s16 b, s16 c)
{
    if (g_arm9_0217EA10[2] != -1) {
        sub_0202b404(g_arm9_0217EA10[2]);
        g_arm9_0217EA10[2] = -1;
    }
    g_arm9_0217EA10[2] = sub_0202a7c4(0x38, 0, sub_02067720);
    if (c != 0) {
        sub_0202b93c(4, 0xa0, 0x20, 0x18, 8, g_arm9_0217EA10[2]);
    }
    {
        u8 *p = sub_02082478_r(g_arm9_0217EA10[2]);
        *(s32 *)(p + 0x50) = a;
        *(s16 *)(p + 0x54) = b;
        *(s16 *)(p + 0x56) = c;
        *(s16 *)(p + 0x58) = 0;
        *(s16 *)(p + 0x5a) = 0;
    }
}
