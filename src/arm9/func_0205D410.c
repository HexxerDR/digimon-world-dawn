#include "types.h"

typedef struct {
    u8 pad0[0x34];
    s32 w34;
    u8 pad38;
    u8 b39;
    u8 pad3a[0x26];
    s16 h60;
} O0205D410;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s32 w8;
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
    s16 h1c;
    s16 h1e;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
} S0205D410;

extern void sub_020688c0(s32, void *);

void func_arm9_0205D410(O0205D410 *o)
{
    S0205D410 s;
    s.w8 = o->w34;
    s.b0 = o->b39;
    s.h2 = 1;
    s.h4 = 1;
    s.hc = 0;
    s.he = 1;
    s.h12 = 2;
    s.h14 = 0xe;
    s.h16 = 0;
    s.h18 = 0;
    s.h1a = 0;
    s.h1c = 0;
    s.h1e = 0;
    s.h20 = 2;
    s.h22 = 2;
    s.h24 = o->h60;
    s.h26 = 2;
    s.h28 = 9;
    sub_020688c0(0, &s);
}


