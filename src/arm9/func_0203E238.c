#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
} O0203E238;

typedef struct {
    s16 x;
    s16 y;
} Pt0203E238;

typedef struct {
    u16 fl;
    u8 pad2[0x16];
    u16 *pc;
    u8 pad1c[2];
    s16 cnt;
    u16 a;
    u16 b;
    s16 c;
    u8 pad26[0x1a];
    s16 x40;
    s16 y42;
    u8 pad44[0x3c];
    u16 h80;
    s16 s82;
    s16 s84;
    u8 pad86[2];
} E0203E238;

typedef struct {
    s16 pad0;
    s16 x;
    s16 pad4;
    s16 y;
} R0203E238;

extern O0203E238 *sub_0208245c(void);
extern void sub_0207ed64(s16 *, s16 *, s32, s32);
extern void sub_0207edac(s16 *, s16 *, s32, s32);
extern s32 sub_0202bee8(s16 *);
extern R0203E238 *func_arm9_02062370(s32);
extern R0203E238 *func_arm9_02062338(s32);
extern void sub_02044514(E0203E238 *);
extern R0203E238 *sub_0207c338(s32);
extern R0203E238 *sub_0207c2f4(s32);
extern void sub_0207c37c(u16, u16, u16);
extern void sub_0207c3c8(s32, u16, u16);
extern E0203E238 data_0214B208[];
extern void (*data_0211DAE4[])(E0203E238 *);

void func_arm9_0203E238(void)
{
    O0203E238 *o;
    Pt0203E238 X[2];
    Pt0203E238 Y[2];
    s32 i;
    s16 vx;
    s16 vy;
    E0203E238 *e;
    s32 st;
    R0203E238 *r;
    u16 fl;

    o = sub_0208245c();
    switch (o->w1c) {
    case 0:
        o->w1c = 300;
        break;
    case 300:
        break;
    case 500:
    default:
        return;
    }
    sub_0207ed64(&X[0].x, &Y[0].x, 0, 0);
    sub_0207edac(&X[1].x, &Y[1].x, 0, 0);
    e = data_0214B208;
    for (i = 0; i < 32; i++, e++) {
        if (o->w1c != 300) {
            return;
        }
        fl = e->fl;
        if (fl & 1) {
            if (e->a != 0xffff) {
                st = 0;
            } else {
                st = (e->b != 0xffff) ? 1 : -1;
            }
            if (st != -1) {
                if (fl & 8) {
                    if (sub_0202bee8(&e->c) == 0) {
                        e->c = 0xffff;
                        e->fl &= ~0xc;
                    }
                    vx = e->x40;
                    vy = e->y42;
                } else if (fl & 0x100) {
                    vx = e->s82 - X[st].y;
                    vy = e->s84 - Y[st].y;
                } else if (fl & 0x200) {
                    if (st != 0) {
                        r = func_arm9_02062370(e->h80);
                    } else {
                        r = func_arm9_02062338(e->h80);
                    }
                    if (r == 0) {
                        sub_02044514(e);
                        st = -1;
                    } else {
                        vx = r->x + e->s82 - X[st].y;
                        vy = r->y + e->s84 - Y[st].y;
                    }
                } else {
                    if (st != 0) {
                        r = sub_0207c338(e->b);
                    } else {
                        r = sub_0207c2f4(e->a);
                    }
                    if (r != 0) {
                        vx = r->x;
                        vy = r->y;
                    }
                }
                if (st == 0) {
                    sub_0207c37c(e->a, vx, vy);
                } else if (st == 1) {
                    sub_0207c3c8(e->b, vx, vy);
                }
            }
            if ((e->fl & 4) == 0) {
                e->fl |= 0x80;
                while (e->fl & 0x80) {
                    data_0211DAE4[*e->pc++](e);
                }
            } else if (e->cnt > 0) {
                e->cnt--;
                if (e->cnt < 1) {
                    e->fl &= ~4;
                }
            }
        }
    }
}
