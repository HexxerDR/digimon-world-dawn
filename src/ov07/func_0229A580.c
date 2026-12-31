#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad1[8 - 4];
    s16 h8;
} Sel0229A580;

typedef struct {
    u8 pad0[8];
    s32 w8;
} Item0229A580;

typedef struct {
    u8 pad0[0x1c4];
    s32 *p1c4;
    u8 pad1[0x33c - 0x1c8];
    s32 w33c;
    u8 pad2[0x860 - 0x340];
    Item0229A580 *tbl[1];
} In0229A580;

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1[0x24 - 0x1e];
    In0229A580 *p24;
    u8 pad2[0x3c - 0x28];
    Sel0229A580 *p3c;
    Sel0229A580 *p40;
    Sel0229A580 *p44;
} Obj0229A580;

extern s32 g_022A4828[];

Obj0229A580 *func_02082478(s32);
s32 func_020824B8(s32);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
void sub_0207c034(s32, s32, s32);
u32 func_02080ABC(void);
s32 sub_0202b828(s32);
s32 sub_0205f820(s32, s32, s32);
void sub_0204bfa4(s32);
void sub_020677e0(void);
s32 sub_020801a8(s32, s32, s32, s32);

void func_ov07_0229A580(s32 a, s32 b, s32 c)
{
    s32 changed;
    s32 h;
    Sel0229A580 *p44;
    Obj0229A580 *o;
    Sel0229A580 *s;
    Item0229A580 *e;

    o = func_02082478(g_022A4828[0]);
    p44 = o->p44;
    changed = 0;
    h = func_020824B8(c);
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        s = o->p3c;
        if (s->h8 != a) {
            changed = 1;
            s->h8 = a;
        }
    }
    if (changed == 1) {
        if (p44->h8 == 5) {
            sub_0207c034(o->p24->w33c, o->p3c->h8 + 3, -1);
        } else {
            sub_0207c034(o->p24->w33c, o->p3c->h8, -1);
        }
    }
    if ((func_02080ABC() & 1) || sub_0202b828(h) != 0) {
        switch (o->p3c->h8) {
        case 0:
            e = o->p24->tbl[o->p44->h8 + o->p44->h2];
            if (e == 0) {
                return;
            }
            if (sub_0205f820(*o->p24->p1c4, *(s32 *)e, o->p40->h8) != 0) {
                sub_0204bfa4(1);
                sub_020677e0();
                o->h1c = 0x528;
            } else {
                sub_0204bfa4(4);
            }
            return;
        case 1:
            e = o->p24->tbl[o->p44->h8 + o->p44->h2];
            if (e == 0) {
                return;
            }
            if (!(e->w8 != 0 && e->w8 != -1)) {
                sub_0204bfa4(1);
                sub_020677e0();
                o->h1c = 0x910;
            } else {
                sub_0204bfa4(4);
            }
            return;
        case 2:
            sub_0204bfa4(3);
            sub_020677e0();
            o->h1c = 0xcf8;
            return;
        }
    } else {
        if ((func_02080ABC() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
            sub_0204bfa4(3);
            o->h1c = 0x2468;
        }
    }
}
