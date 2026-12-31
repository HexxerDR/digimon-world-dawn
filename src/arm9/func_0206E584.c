#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[6];
    s32 w0c;
    u8 pad10[8];
    u16 h18;
    u8 pad1a[0xba];
    s32 wd4;
} S0206E584;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} T0206E584;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
} U0206E584;

extern s32 g_arm9_0217EA10[];
extern S0206E584 g_arm9_0217EEE8;
extern T0206E584 *sub_0207c338(s32);
extern T0206E584 *sub_0207c2f4(s32);
extern U0206E584 *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_0205ffb8(s32);

void func_arm9_0206E584(void)
{
    U0206E584 *t;
    S0206E584 *p;
    T0206E584 *r;

    p = &g_arm9_0217EEE8;
    if ((((u8 *)g_arm9_0217EA10)[0x4d9] & 1) == 0) {
        return;
    }
    if (p->b0 == 0xff) {
        if ((p->h18 & 1) != 0) {
            r = sub_0207c338(p->w0c);
            if (r != 0) {
                r->h2 = (p->h2 + 9) * 8;
                r->h6 = (p->h4 - 1) * 8;
            }
        } else {
            r = sub_0207c2f4(p->w0c);
            if (r != 0) {
                r->h2 = (p->h2 + 9) * 8;
                r->h6 = (p->h4 - 1) * 8;
            }
        }
    } else {
        t = sub_0204fbdc(p->b0);
        if ((p->h18 & 1) != 0) {
            r = sub_0207c338(p->w0c);
            if (r != 0) {
                r->h2 = (t->he + (p->h2 + 9)) * 8;
                r->h6 = (t->h10 + (p->h4 - 1)) * 8;
            }
        } else {
            r = sub_0207c2f4(p->w0c);
            if (r != 0) {
                r->h2 = (t->he + (p->h2 + 9)) * 8;
                r->h6 = (t->h10 + (p->h4 - 1)) * 8;
            }
        }
    }
    if ((p->b1 & 2) != 0) {
        p->b1 = p->b1 & ~2;
        sub_0204fe74(p->b0, 0, 0, t->h12, t->h14, 0);
        sub_0205ffb8(p->wd4);
    }
}
