#include "types.h"

typedef struct {
    u8 pad0[0xc];
    s32 w0c;
    s32 w10;
} O020DD19C;

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern void sub_020dd21c(O020DD19C *);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);

void func_arm9_020DD19C(O020DD19C *o, u32 n)
{
    s32 r;
    u32 u;
    if (o->w0c != 0) {
        sub_020dd21c(o);
    }
    o->w10 = n;
    if (o->w10 > 0) {
        r = sub_020c6d68(g_arm9_0218EA0C[0], o->w10, 4);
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
        o->w0c = r;
    }
}
