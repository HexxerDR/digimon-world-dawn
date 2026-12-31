#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
} Sel02299874;

typedef struct {
    u8 pad0[0x340];
    s32 w340;
} Sub02299874;

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1[0x24 - 0x1e];
    Sub02299874 *sub;
    u8 pad2[0x40 - 0x28];
    Sel02299874 *sel;
} Obj02299874;

extern Obj02299874 *g_022A4828[];

Obj02299874 *func_02082478(s32);
s32 func_020824B8(s32);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
void sub_0207c034(s32, s32, s32);
u32 func_02080ABC(void);
s32 sub_0202b828(s32);
void sub_0204bfa4(s32);
void func_02299864(Obj02299874 *);
void sub_020677e0(void);

void func_ov07_02299874(s32 a, s32 b, s32 c)
{
    s32 r;
    Obj02299874 *o;
    s32 f;

    o = func_02082478((s32)g_022A4828[0]);
    f = 0;
    r = func_020824B8(c);
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        if (o->sel->h8 != a) {
            o->sel->h8 = a;
            f = 1;
        }
    }
    if (f == 1) {
        sub_0207c034(o->sub->w340, o->sel->h8, -1);
    }
    if ((func_02080ABC() & 1) == 0 && sub_0202b828(r) == 0) {
        return;
    }
    sub_0204bfa4(1);
    switch (o->sel->h8) {
    case 0:
        func_02299864(o);
        sub_020677e0();
        o->h1c = 0x51e;
        break;
    case 1:
        func_02299864(o);
        sub_020677e0();
        o->h1c = 0x906;
        break;
    case 2:
        func_02299864(o);
        sub_020677e0();
        o->h1c = 0xcee;
        break;
    }
}
