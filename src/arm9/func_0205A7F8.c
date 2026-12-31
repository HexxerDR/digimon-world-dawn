#include "types.h"

extern s32 sub_0202981c(s32, u32 *);
extern s32 sub_020299e4(void);
extern s32 sub_02029a08(s32, s32);
extern void sub_02049afc(void);
extern void sub_02049a58(void);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern u32 g_arm9_021357C8[];
extern u8 g_arm9_02170E60[];
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];

s32 func_arm9_0205A7F8(void)
{
    u8 *g;
    s32 a;
    s32 b;
    s32 h;
    u32 t;
    s32 n;

    g = g_arm9_02170E60;
    if (sub_0202981c(0x1001, g_arm9_021357C8) == 0) {
        sub_02049afc();
        sub_02049a58();
        return -1;
    }
    n = sub_020299e4();
    if (((n - 1) & 0x7b2c) != 0) {
        a = n;
    } else {
        a = 0;
    }
    b = ~(n - 1) & 0x7b2c;
    h = sub_020c6d68(g_arm9_0218EA0C[0], b + a, 4);
    if (h != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_arm9_0218EA10[0]) t = g_arm9_0218EA10[0];
        g_arm9_0218EA10[0] = t;
    }
    *(s32 *)(g + 0xc) = h;
    if (sub_02029a08(h, b + a) != 0) return 1;
    sub_02049afc();
    sub_02049a58();
    return 0;
}
