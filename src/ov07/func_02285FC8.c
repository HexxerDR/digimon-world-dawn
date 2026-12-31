#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1[0x28 - 0x1e];
    s16 h28;
    s16 h2a;
    u8 pad2[0x68 - 0x2c];
    s32 w68;
} Obj02285FC8;

extern Obj02285FC8 *g_022A4780;

s32 func_020824B8(s32);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
u32 func_02080ABC(void);
s32 sub_0202b828(s32);
s32 sub_020801a8(s32, s32, s32, s32);
void sub_0204bfa4(s32);
void sub_0207c034(s32, s32, s32);

void func_ov07_02285FC8(s32 a, s32 b, s32 c)
{
    s32 r;
    s32 f;
    Obj02285FC8 *o;

    o = g_022A4780;
    r = func_020824B8(c);
    f = 0;
    sub_0208118c();
    sub_0208119c();
    switch (a) {
    case 0:
        if (o->h28 != a) {
            o->h2a = o->h28;
            o->h28 = a;
            f = 1;
        }
        break;
    case 1:
        if (o->h28 != a) {
            o->h2a = o->h28;
            o->h28 = a;
            f = 1;
        }
        break;
    }
    if ((func_02080ABC() & 1) != 0 || sub_0202b828(r) != 0 || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(1);
        switch (o->h28) {
        case 0:
            f = 1;
            o->h1c = 0x3f2;
            break;
        case 1:
            f = 1;
            o->h1c = 0x7da;
            break;
        }
    }
    if (f != 1) {
        return;
    }
    sub_0207c034(o->w68, o->h28 + 1, -1);
}
