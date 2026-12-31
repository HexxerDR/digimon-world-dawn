#include "types.h"

typedef struct {
    u8 type;
    u8 c;
    u8 b2;
    u8 pad3;
    s32 v4;
    u16 a8;
    u16 ba;
    u8 padc[4];
    u16 d10;
    u16 h12;
    u16 h14;
    u8 pad16[2];
} E0204D1E0;

extern s32 sub_0204d788(E0204D1E0 *);

s32 func_arm9_0204D1E0(s32 a, s32 b, s32 c, s32 d, s32 e, E0204D1E0 *p)
{
    s32 idx = sub_0204d788(p);

    if (e > 0) {
        p[idx].type = 2;
    } else {
        p[idx].type = 4;
    }
    if (e == 10000) {
        p[idx].type = 3;
    } else if (e == -10000) {
        p[idx].type = 5;
    }
    p[idx].c = c;
    p[idx].b2 = 0;
    p[idx].d10 = d;
    p[idx].h12 = 0;
    p[idx].h14 = 0;
    p[idx].a8 = a;
    p[idx].ba = b;
    if (e < 0) {
        e = -e;
    }
    if (d == 0) {
        d = 1;
    }
    p[idx].v4 = e * b / d;
    return idx;
}
