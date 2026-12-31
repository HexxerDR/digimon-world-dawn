#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];

s32 func_arm9_0207D5A4(s32 *n, s32 a, s32 **b, s32 *c, s32 d, s32 e)
{
    s32 r4;
    u32 t;
    s32 v;
    s32 m = -1;
    if (n != 0) {
        v = n[0];
        while (v != m) {
            if (v == 0) {
                return 0;
            }
            n += 4;
            v = n[0];
        }
        if (c != 0 && d != 0) {
            r4 = sub_020c6d68(g_arm9_0218EA0C[0], d, 4);
            if (r4 != 0) {
                sub_020807b4();
            }
            if (sub_0202a5f4() != 0) {
                t = sub_020807f4();
                if (t <= g_arm9_0218EA10[0]) {
                    t = g_arm9_0218EA10[0];
                }
                g_arm9_0218EA10[0] = t;
            }
            if (r4 == 0) {
                return 0;
            }
            n[2] = r4;
            *c = r4;
        } else {
            n[2] = 0;
        }
        n[0] = a;
        n[1] = e;
        if (b != 0) {
            *b = n;
        }
    }
    return 1;
}
