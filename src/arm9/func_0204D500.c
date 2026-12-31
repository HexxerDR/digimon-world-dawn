#include "types.h"

typedef struct {
    u8 type;
    u8 c;
    u8 b2;
    u8 pad3;
    s32 w4;
    u16 a8;
    u16 ba;
    u8 padc[4];
    s16 d10;
    s16 h12;
    s16 h14;
    u8 pad16[2];
} E0204D500;

extern s32 sub_0204d788(E0204D500 *);

s32 func_arm9_0204D500(u16 a, u16 b, s8 c, s16 d, s16 e, E0204D500 *t)
{
    s32 idx;
    s32 av;

    idx = sub_0204d788(t);
    if (d < 1) {
        d = 1;
    }
    if (e < 0) {
        av = -e;
    } else {
        av = e;
    }
    if (e > 0) {
        t[idx].type = 8;
    } else {
        t[idx].type = 0xa;
    }
    if (e == 0x2710) {
        t[idx].type = 9;
    } else if (e == -0x2710) {
        t[idx].type = 0xb;
    }
    t[idx].c = c;
    t[idx].b2 = 0;
    t[idx].d10 = d;
    t[idx].h12 = 0;
    t[idx].h14 = b / d - 1;
    t[idx].a8 = a;
    t[idx].ba = b;
    t[idx].w4 = av * 2;
    return idx;
}
