#include "types.h"
#include "arm9_d.h"

typedef struct {
    u16 a, b, c, d;
} Q0203642C;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    u8 pad12[0x1c];
    u8 b2e;
} V0203642C;

extern V0203642C *sub_0204fbdc(u8);
extern void sub_02034314(void *, void *);
extern s32 sub_0203d720(s16);
extern void sub_0204ff5c(u8, s8, Q0203642C, s32, s32);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern void sub_0207c37c(u16, s16, s16);
extern s32 sub_02030850(s32);
extern void sub_0207c034(s32, s16, s32);

void sub_0207c034__fit(s32, s32 p1, s32);
void sub_0207c37c__fit(u16, s32 p1, s32 p2);
void func_arm9_0203642C(u8 view, u8 *o, s32 mode)
{
    V0203642C *v;
    u8 buf[0x20];
    Q0203642C q;
    void *bp;
    s32 r;
    u16 id;
    u16 *p;

    p = 0;
    v = sub_0204fbdc(view);
    switch (mode) {
    case 0:
        sub_02034314(buf, o + 0x15c);
        id = *(u32 *)(o + 4);
        break;
    case 1:
        p = (u16 *)(o + 0x12c);
        break;
    case 2:
        p = (u16 *)(o + 0x134);
        break;
    case 3:
        p = (u16 *)(o + 0x13c);
        break;
    case 4:
        p = (u16 *)(o + 0x144);
        break;
    case 5:
        p = (u16 *)(o + 0x14c);
        break;
    case 6:
        p = (u16 *)(o + 0x154);
        break;
    }
    if (mode != 0) {
        sub_02034314(buf, p + 1);
        id = p[0];
    }
    bp = buf;
    r = sub_0203d720(id);
    q.a = 0x20;
    if (mode < 1) {
        q.b = 0;
    } else if (mode < 3) {
        q.b = 9;
    } else {
        q.b = 0xc;
    }
    q.c = 0x14;
    q.d = 2;
    sub_0204ff5c(view, -1, q, 0, 0);
    sub_02051724(view, 10, 3, 5, 2, bp, 0, 2, 0x80);
    sub_02051724(view, 7, 5, 8, 2, (void *)r, 10, 1, 0);
    sub_0207c37c__fit(v->b2e, v->he * 8 + 0x20, v->h10 * 8 + 0x38);
    r = sub_02030850(id);
    sub_0207c034__fit(v->b2e, r, -1);
}
