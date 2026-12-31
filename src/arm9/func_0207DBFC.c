#include "types.h"
#include "arm9_cb.h"

extern void sub_0200ae30(u8 *);
extern s32 sub_0200aae0(u8 *, s32);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern s32 sub_0200a95c_r(u8 *, s32, s32);
extern void sub_0200aa98(u8 *);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];

s32 func_arm9_0207DBFC(s32 a)
{
    u8 buf[0x48];
    s32 r = 0;
    s32 n;
    u32 u;

    sub_0200ae30(buf);
    if (sub_0200aae0(buf, a) != 0) {
        n = *(s32 *)(buf + 0x28) - *(s32 *)(buf + 0x24);
        r = sub_020c6d68(g_arm9_0218EA0C[0], n, -8);
        if (r != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            u = sub_020807f4();
            if (u <= g_arm9_0218EA10[0]) {
                u = g_arm9_0218EA10[0];
            }
            g_arm9_0218EA10[0] = u;
        }
        if (n != sub_0200a95c_r(buf, r, n)) {
            if (r != 0) {
                sub_020807cc();
            }
            sub_020c6d28(g_arm9_0218EA0C[0], (void *)r);
            r = 0;
        }
        sub_0200aa98(buf);
    }
    return r;
}
