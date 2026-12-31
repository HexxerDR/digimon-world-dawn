#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 b1e;
    u8 b1f;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    s16 h2c;
    s16 h2e;
    s16 h30;
    s16 h32;
    s16 h34;
    s16 h36;
    s16 h38;
    u8 pad3a[2];
    s16 h3c;
    u8 b3e;
    u8 b3f;
} O0207E360;

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
} I0207E360;

extern s32 g_arm9_0218A490[];
extern char g_arm9_0207E45C[];
extern O0207E360 *sub_02082320(char *, s32);
extern s32 sub_020824b8(O0207E360 *);
extern void sub_0207e99c(s32, s32);

s32 func_arm9_0207E360(I0207E360 *in)
{
    s32 *p = 0;
    s32 i;
    O0207E360 *o;

    for (i = 0; i < 4; i++) {
        if (g_arm9_0218A490[i] == -1) {
            p = &g_arm9_0218A490[i];
            break;
        }
    }
    if (p == 0) {
        return -1;
    }
    o = sub_02082320(g_arm9_0207E45C, 0xf00b);
    *p = sub_020824b8(o);
    o->h1c = 0;
    o->b1e = 0;
    o->b1f = 0;
    o->h22 = 0;
    o->h20 = 0;
    o->h24 = 0;
    o->h26 = 0;
    o->h28 = 0;
    o->h2a = in->h0;
    o->h2c = in->h2;
    o->h2e = in->h4;
    o->h30 = in->h6;
    o->h32 = 0;
    o->h34 = in->ha;
    o->h36 = 0x100 / in->ha;
    o->h38 = in->h8;
    o->b3e = 0;
    o->h3c = 0;
    o->b3f = 0;
    sub_0207e99c(*p, in->hc);
    return *p;
}
