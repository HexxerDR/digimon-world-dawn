#include "types.h"

void sub_0200ae30(u8 *);
s32 sub_0200aae0(u8 *, s32);
void sub_0200a8f0(u8 *, u32, s32);
s32 sub_0200a95c_r(u8 *, s32, s32);
s32 sub_020c6d68(s32, u32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_0200aa98(u8 *);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];

s32 func_arm9_02080244(u8 *a, s32 b)
{
    u8 st[0x48];
    u32 w[2];
    s32 r;
    u32 t;

    sub_0200ae30(st);
    sub_0200aae0(st, (s32)a);
    sub_0200a8f0(st, (u32)(b * 8 + 4), 0);
    sub_0200a95c_r(st, (s32)w, 8);
    w[1] = w[1] & ~0xc0000000;
    sub_0200a8f0(st, w[0], 0);
    r = sub_020c6d68(g_arm9_0218EA0C[0], w[1], -8);
    if (r != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_arm9_0218EA10[0]) {
            t = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = t;
    }
    sub_0200a95c_r(st, r, (s32)w[1]);
    sub_0200aa98(st);
    return r;
}
