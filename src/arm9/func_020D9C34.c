#include "types.h"
#include "arm9_cb.h"

extern void sub_020d9cd0(void);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_02007528(void *, u8, s32);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern s32 *g_arm9_021F8198[];

void func_arm9_020D9C34(void)
{
    s32 *p;
    u32 t;
    if (g_arm9_021F8198[0] != 0) {
        sub_020d9cd0();
    }
    p = (s32 *)sub_020c6d68(g_arm9_0218EA0C[0], 0x3d6c, 4);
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
    g_arm9_021F8198[0] = p;
    sub_02007528(p, 0, 0x3d6c);
    g_arm9_021F8198[0][0] = 0;
}

