#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 pad0[0x24];
    u16 h24;
    u8 pad26[0xa];
    s32 w30;
    s32 w34;
    s32 w38;
    u8 pad3c[5];
    u8 b41;
    u8 b42;
    u8 b43;
    u8 pad44[6];
    s16 h4a;
} Obj2DB0C;

extern s32 sub_0203c5e8(s32);
extern s32 sub_0203db14(s32);
extern void sub_020517e8(u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, u16);

void func_arm9_0202DB0C(Obj2DB0C *o)
{
    u16 b;
    u16 a;
    s32 v;
    s32 n;

    a = 0;
    b = 0;
    if ((o->h24 & 0x40) == 0) {
        b |= 4;
    }
    if ((o->h24 & 0x80) == 0) {
        a |= 4;
    }
    if ((o->h24 & 0x10) == 0) {
        v = sub_0203c5e8(o->w30);
        n = sub_0203db14(v);
        sub_020517e8(o->b41, 1, 4 - n, 0x18, n * 2, v, 0, o->h4a, 3, 2, b);
    }
    if ((o->h24 & 8) == 0) {
        v = sub_0203c5e8(o->w34);
        n = sub_0203db14(v);
        sub_020517e8(o->b42, 1, 3 - n, 0x18, n * 2, v, 0x90, o->h4a, 0xe, 2, a);
        v = sub_0203c5e8(o->w38);
        n = sub_0203db14(v);
        sub_020517e8(o->b43, 1, 3 - n, 0x18, n * 2, v, 0xf0, o->h4a, 0xe, 2, a);
    }
}
