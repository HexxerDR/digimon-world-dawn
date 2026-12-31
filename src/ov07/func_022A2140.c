#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    s16 h20;
    u8 pad1[0x6c - 0x22];
    s16 h6c;
    s16 h6e;
} Obj022A2140;

typedef struct {
    u8 pad0[0x5e];
    s16 h5e;
} Res022A2140;

extern struct {
    u8 pad0[0x14];
    Obj022A2140 *p14;
} g_022A4880;
extern s16 g_022A46EC[];
extern s32 g_022A469C[];

s32 sub_0208113c(void);
s32 sub_0208115c(void);
s32 sub_0208114c(void);
s32 sub_022a2aa4(s16 *, s32);
void sub_0207c034(s32, s32, s32);
s32 sub_020801a8(s32, s32, s32, s32);
s32 func_0202B868(s32);
void sub_022a3d78(void);
void sub_022a0af8(void);
void sub_022a1034(Obj022A2140 *);
void sub_022a0af4(void);
void sub_022a3d04(void);
void func_ov07_022A0A40(Obj022A2140 *);
void sub_022a3300(Obj022A2140 *);
void sub_022a3dec(Obj022A2140 *);
void sub_022a3744(Obj022A2140 *);
void sub_020677e0(void);

void func_ov07_022A2140(s32 a, s32 b, Res022A2140 *c)
{
    s32 i;
    Obj022A2140 *o;
    s32 h;
    s32 changed;

    o = g_022A4880.p14;
    h = func_020824B8((s32)c);
    changed = 0;
    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        sub_0208118c();
        sub_0208119c();
        if (sub_0208115c() != 0) {
            c->h5e = 0;
        }
    }
    if (sub_022a2aa4(g_022A46EC, 4) == 0) {
        if (sub_0208114c() != 0) {
            c->h5e = 1;
        }
    }
    if (c->h5e == 1) {
        return;
    }
    switch (a) {
    case 0:
        if (o->h6c != a) {
            o->h6c = a;
            changed = 1;
        }
        break;
    case 1:
        if (o->h6c != a) {
            o->h6c = a;
            changed = 1;
        }
        break;
    case 2:
        if (o->h6c != a) {
            o->h6c = a;
            changed = 1;
        }
        break;
    case 3:
        if (o->h6c != a) {
            o->h6c = a;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        for (i = 0; i < 4; i++) {
            if (o->h6c == i) {
                sub_0207c034(g_022A469C[o->h6c], 1, -1);
            } else {
                sub_0207c034(g_022A469C[i], 0, -1);
            }
        }
    }
    if ((func_02080ABC() & 1) == 0 && sub_020801a8(0x38, 0xa8, 0x38, 0x10) == 0) {
        if (func_0202B868(h) == 0) {
            return;
        }
    }
    sub_022a3d78();
    sub_0204bfa4(1);
    switch (o->h6c) {
    case 0:
        sub_022a0af8();
        sub_022a1034(o);
        sub_022a3300(o);
        break;
    case 1:
        sub_022a1034(o);
        func_ov07_022A0A40(o);
        sub_022a0af4();
        sub_022a3dec(o);
        sub_022a3d04();
        sub_022a3744(o);
        break;
    case 2:
        o->h20 = 0x7ee;
        *(s16 *)(o->p1c + 0x11bf8) = 0;
        sub_020677e0();
        break;
    case 3:
        sub_020677e0();
        o->h20 = 0x406;
        break;
    }
    o->h6e = o->h6c;
}
