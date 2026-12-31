#include "types.h"

typedef struct {
    u16 a;
    s32 b;
    s32 c;
    s8 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    u16 i;
    u16 j;
    u16 k;
    u16 l;
    u16 m;
    s32 n;
} Cb20E56A4Arg;

u8 sub_0204e95c(s32, s32, s8);
u8 sub_0204f510(void *);
s32 sub_0203deb4(u16);
void sub_02051a04(u8, s32, s16, s32, s16, s32, s32, s32, s32, s32, u16);

void func_arm9_020E56A4(s8 *o)
{
    Cb20E56A4Arg arg;
    s32 t;

    o[0x50] = sub_0204e95c(0x9f, -1, 0xb);
    arg.a = 3;
    arg.b = -15;
    arg.c = 7;
    arg.d = (s8)o[0x50];
    arg.e = 0x13;
    arg.f = 2;
    arg.g = 0xd;
    arg.h = 0xa;
    arg.i = 0;
    arg.j = 0;
    arg.k = 0xffff;
    arg.l = 0x50;
    arg.m = 0xffff;
    arg.n = 0;
    o[0x51] = sub_0204f510(&arg);
    t = sub_0203deb4(0xbf);
    sub_02051a04(o[0x51], 2, 1, 0xa, 8, t, 0, 0xb, 3, 2, 0);
    o[0x52] = 0;
    o[0x53] = 0;
}
