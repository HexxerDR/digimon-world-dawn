#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
} Sel0229A870;

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1[0x24 - 0x1e];
    u8 *p24;
    u8 pad2[0x48 - 0x28];
    Sel0229A870 *sel;
} Obj0229A870;

extern s32 g_022A4828[];

Obj0229A870 *func_02082478(s32);
s32 func_020824B8(s32);
void sub_0207c034(s32, s32, s32);
u32 func_02080ABC(void);
s32 sub_0202b828(s32);
void sub_0204bfa4(s32);
void sub_0229a83c(Obj0229A870 *);

void func_ov07_0229A870(s32 a, s32 b, s32 c)
{
    s32 r;
    Obj0229A870 *o;
    s32 changed;
    s16 s;

    o = func_02082478(g_022A4828[0]);
    changed = 0;
    r = func_020824B8(c);

    if (a != -1) {
        if (o->sel->h8 != a) {
            changed = 1;
            o->sel->h8 = a;
        }
    }
    if (changed == 1) {
        sub_0207c034(*(s32 *)(o->p24 + 0x344), o->sel->h8, -1);
    }
    if ((func_02080ABC() & 1) == 0 && sub_0202b828(r) == 0) {
        return;
    }
    sub_0204bfa4(1);
    s = o->sel->h8;
    switch (s) {
    case 0:
        sub_0229a83c(o);
        o->h1c = o->h1c + 1;
        break;
    case 1:
        sub_0229a83c(o);
        o->h1c = o->h1c + 2;
        break;
    }
}
