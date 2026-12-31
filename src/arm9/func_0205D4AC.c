#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s32 w0c;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18[4];
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    u8 b2c;
    u8 pad2d[3];
} S0205D4AC;

typedef struct {
    u8 pad[0x34];
    s32 w34;
    u8 pad2[2];
    u8 b3a;
    u8 pad3[0x29];
    s16 h64;
} O0205D4AC;

void func_arm9_0205D4AC(O0205D4AC *o)
{
    S0205D4AC s;
    sub_02007528(&s, 0, 0x30);
    s.w0c = o->w34;
    s.b0 = o->b3a;
    s.h2 = 1;
    s.h4 = 5;
    s.h6 = 1;
    s.h8 = 1;
    s.h10 = 7;
    s.h12 = 8;
    s.h14 = 9;
    s.h16 = 0xe;
    s.h24 = 2;
    s.h26 = o->h64;
    s.h28 = 2;
    s.h2a = 0;
    s.h22 = 1;
    s.b2c = 0;
    sub_02069768(0, &s);
}
