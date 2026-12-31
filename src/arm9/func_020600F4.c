#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];

u16 *func_arm9_020600F4(u16 **tbl)
{
    u16 *p;
    s32 i;
    s32 n;
    u32 t;
    p = (u16 *)sub_020c6d68(g_arm9_0218EA0C[0], 0x3ea, -16);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_arm9_0218EA10[0]) {
            t = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = t;
    }
    i = 0;
    n = i;
    for (; i < 0x1f5; i++) {
        if (*tbl[i] != 0) {
            p[i] = n;
            n++;
        }
    }
    return p;
}
