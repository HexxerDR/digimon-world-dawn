#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern u8 *sub_0203d720_r(s32);

s32 *func_arm9_0206006C(void)
{
    s32 i;
    s32 *p;
    u32 v;

    p = (s32 *)sub_020c6d68(g_arm9_0218EA0C[0], 0x7d4, -16);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_arm9_0218EA10[0]) {
            v = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = v;
    }
    for (i = 0; i < 0x1f5; i++) {
        p[i] = (s32)sub_0203d720_r((s16)i);
    }
    return p;
}

