#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    s16 h1e;
    s16 h20;
    u8 pad22[6];
    s16 h28;
    s16 h2a;
    u8 pad2c[8];
    s32 w34;
    u8 pad38[4];
    u8 b3c[1];
} S0204BD40;

extern s32 g_arm9_0218EA7C;
extern void sub_020c3454(u8 *, s32);
extern void sub_020c51c8(s32, s32);
extern void sub_020c5238(s32, s32);
extern void sub_020c54e4(u8 *, s32);
extern s32 sub_020c4538(s32);

void func_arm9_0204BD40(S0204BD40 *p)
{
    s32 v = p->h20;

    switch (v) {
    case -2:
        sub_020c3454(p->b3c, p->h2a);
        p->h28 = p->h2a;
        p->h1c = 1;
        p->h20 = -1;
        return;
    case -1:
        return;
    }
    if (p->h1e == -1) {
        sub_020c51c8(v + 0x56, g_arm9_0218EA7C);
        sub_020c5238(v, g_arm9_0218EA7C);
        sub_020c54e4(p->b3c, v);
        p->w34 = sub_020c4538(g_arm9_0218EA7C);
        p->h1e = p->h20;
        p->h20 = -1;
    } else {
        sub_020c3454(p->b3c, p->h2a);
        p->h28 = p->h2a;
        p->h1c = 1;
    }
}
