#include "types.h"
#include "arm9_cb.h"
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_02007528(void *, u8, s32);
s32 func_arm9_020DBDA0(u32 a, s32 b)
{
    s32 r = sub_020c6d68(g_arm9_0218EA0C[0], a, b);
    u32 t;
    if (r != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_arm9_0218EA10[0]) t = g_arm9_0218EA10[0];
        g_arm9_0218EA10[0] = t;
    }
    sub_02007528((void *)r, 0, a);
    return r;
}
