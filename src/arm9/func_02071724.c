#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u16 h6;
    s32 w8;
    u16 hc;
    s16 he;
    s16 h10;
    u16 h12;
    u16 h14;
    u16 h16;
    u8 buf18[0x28];
    u8 buf40[0x28];
} P2071724;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    u16 h6;
    u16 h8;
    s16 ha;
    s16 hc;
    u16 he;
    u16 h10;
} I2071724;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Q2071724;

extern P2071724 g_arm9_0217EB0C[];
extern void sub_0201A154(u8 *, s32, s32);
extern Q2071724 *sub_0204fbdc(u8);
extern s32 sub_0207aaa8(u16, s32, s32, u16, u16);
extern s32 sub_0207a944(u16, s32, s32, u16, u16);
extern void sub_0207c078(s32, s16, s32);
extern void sub_0207c034(s32, s16, s32);

void func_arm9_02071724(s16 idx, I2071724 *in)
{
    P2071724 *p = &g_arm9_0217EB0C[idx];
    Q2071724 *q;

    if (p->b1 & 1) return;
    p->h6 = in->h6;
    p->b0 = in->b0;
    p->b1 = 3;
    p->h2 = in->h2;
    p->h4 = in->h4;
    p->hc = in->h8;
    p->he = in->ha;
    p->h10 = in->hc;
    p->h12 = in->he;
    p->h14 = in->h10;
    p->h16 = 0x98;
    sub_0201A154(p->buf18, 0, 0x28);
    sub_0201A154(p->buf40, 0, 0x28);
    if (p->b0 != 0xff) {
        q = sub_0204fbdc(p->b0);
        if (p->h14 & 1) {
            p->w8 = sub_0207aaa8(0x201, (q->he + (p->h2 + 1)) << 3, (q->h10 + (p->h4 + 1)) << 3, p->hc, 0);
            sub_0207c078(p->w8, 1, -1);
        } else {
            p->w8 = sub_0207a944(0x201, (q->he + (p->h2 + 1)) << 3, (q->h10 + (p->h4 + 1)) << 3, p->hc, 0);
            sub_0207c034(p->w8, 1, -1);
        }
    } else {
        if (p->h14 & 1) {
            p->w8 = sub_0207aaa8(0x201, (p->h2 + 1) << 3, (p->h4 + 1) << 3, p->hc, 0);
            sub_0207c078(p->w8, 1, -1);
        } else {
            p->w8 = sub_0207a944(0x201, (p->h2 + 1) << 3, (p->h4 + 1) << 3, p->hc, 0);
            sub_0207c034(p->w8, 1, -1);
        }
    }
}
