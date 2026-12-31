#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} O0206700C;

extern O0206700C *sub_0207c2f4_r(s32);
extern O0206700C *sub_0207c338_r(s32);

void func_arm9_0206700C(s32 x, s32 y, s32 a, s32 b, s32 c, u8 flag)
{
    O0206700C *p;
    O0206700C *q;
    O0206700C *r;
    s16 yy;

    if (flag == 0) {
        p = sub_0207c2f4_r(a);
        q = sub_0207c2f4_r(b);
        r = sub_0207c2f4_r(c);
    } else {
        p = sub_0207c338_r(a);
        q = sub_0207c338_r(b);
        r = sub_0207c338_r(c);
    }
    yy = y;
    p->h2 = x;
    p->h6 = yy;
    q->h2 = x + 0xe;
    q->h6 = yy;
    r->h2 = x + 0x1c;
    r->h6 = yy;
}
