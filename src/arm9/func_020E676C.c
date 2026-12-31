#include "types.h"
#include "arm9_d.h"

typedef struct {
    s32 w0;
    s32 w4;
    s16 h8;
    s16 ha;
    s32 wc;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1c;
} Ent020E676C;

typedef struct {
    u8 pad0[0x28];
    u8 *p28;
    Ent020E676C *p2c;
} O020E676C;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[2];
    s16 ha;
    u8 padc[2];
    s16 he;
    u8 pad10[0x68];
    s16 h78;
    u16 h7a;
} T020E676C;

typedef struct {
    u16 a;
    u16 b;
} Sp020E676C;

extern u32 sub_0208118c(void);
extern u32 sub_0208119c(void);
extern T020E676C *sub_020d1180(s32, s32);
extern s32 sub_0208113c(void);
extern void sub_020e6cb4(O020E676C *, s32, s32);
extern s32 sub_020e69a0(s32, s32, Sp020E676C);

void func_arm9_020E676C(O020E676C *o, s32 idx)
{
    Ent020E676C *b;
    Ent020E676C *e;
    T020E676C *t;
    Sp020E676C s;

    b = o->p2c;
    e = b + idx;
    s.a = sub_0208118c();
    s.b = sub_0208119c();
    switch (b[idx].w0) {
    case 0:
        t = sub_020d1180(e->wc, e->w4);
        if (sub_0208113c() != 0) {
            t->h7a = (o->p28 + e->w10 * 0xc)[5];
            t->h78 = 0;
            e->w0 = 1;
            return;
        }
        e->h8 = e->h8 - 1;
        t->h2 = e->h8;
        t->h6 = e->ha;
        t->ha = e->h8;
        t->he = e->ha;
        return;
    case 1:
        t = sub_020d1180(e->wc, e->w4);
        if (sub_0208113c() == 0) {
            t->h7a = (o->p28 + e->w10 * 0xc)[4];
            t->h78 = 0;
            e->w0 = 0;
            sub_020e6cb4(o, -1, -1);
            return;
        }
        if (sub_020e69a0(e->wc, e->w4, s) != 1) {
            return;
        }
        t->h7a = (o->p28 + e->w10 * 0xc)[6];
        t->h78 = 0;
        e->w0 = 2;
        sub_020e6cb4(o, e->w10, idx);
        return;
    case 2:
        t = sub_020d1180(e->wc, e->w4);
        if (sub_0208113c() == 0) {
            t->h7a = (o->p28 + e->w10 * 0xc)[4];
            t->h78 = 0;
            e->w0 = 0;
            sub_020e6cb4(o, -1, -1);
            return;
        }
        if (sub_020e69a0(e->wc, e->w4, s) != 0) {
            return;
        }
        t->h7a = (o->p28 + e->w10 * 0xc)[5];
        t->h78 = 0;
        e->w0 = 1;
        sub_020e6cb4(o, -1, -1);
        return;
    }
}
