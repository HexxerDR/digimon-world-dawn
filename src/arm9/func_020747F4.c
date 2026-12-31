#include "types.h"
#include "arm9_cb.h"

typedef void (*Fn020747F4)(void);

typedef struct {
    u8 pad0[0x10];
    Fn020747F4 f10;
    u8 pad14[8];
    s16 h1c;
    s16 h1e;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    s32 w2c;
    s32 w30;
    u8 pad34[8];
    s16 h3c;
    s16 h3e;
    s16 h40;
    s16 h42;
    s16 h44;
    s16 h46;
    s16 h48;
    s16 h4a;
    s16 h4c;
    s16 h4e;
    s16 h50;
    s16 h52;
    s16 h54;
    u8 b56;
    u8 b57;
    u8 b58;
    u8 b59;
    u8 b5a;
    u8 b5b;
} O020747F4;

typedef struct {
    u8 pad0[0x18];
    O020747F4 *w18;
} G020747F4;

extern G020747F4 g_arm9_02180F84;
extern void sub_02074784(void);
extern void sub_02074ca4(void);
extern void sub_02074e6c(void);
extern void func_arm9_02074BAC(void);
extern O020747F4 *sub_02082320_r(Fn020747F4, s32);

void func_arm9_020747F4(s16 a, s16 b, s16 c, s16 d)
{
    O020747F4 *o;
    if (g_arm9_02180F84.w18 != 0) {
        return;
    }
    sub_02074784();
    sub_02074ca4();
    o = sub_02082320_r(sub_02074e6c, 0x124);
    g_arm9_02180F84.w18 = o;
    o->h1c = 0xff;
    o->h1e = a;
    o->h20 = b;
    o->h22 = c;
    o->h24 = b;
    o->h26 = 0;
    o->h28 = d;
    o->h2a = 0;
    o->w2c = 0;
    o->w30 = 0;
    o->h3c = 0;
    o->h3e = 0;
    o->h40 = 0;
    o->b57 = 0;
    o->h42 = 0;
    o->h44 = 0;
    o->h46 = 0;
    o->b58 = 0;
    o->h48 = 0;
    o->h4a = 0;
    o->h4c = 0;
    o->b59 = 0;
    o->h4e = 0;
    o->h50 = 0;
    o->h52 = 0;
    o->h54 = 0;
    o->b5a = 0;
    o->b56 = 0;
    o->b5b = 0;
    o->f10 = func_arm9_02074BAC;
}
