#include "types.h"
#include "arm9_cb.h"

typedef void (*Fn020E4558)(void);

typedef struct {
    u8 pad0[0x10];
    Fn020E4558 f10;
    u8 pad14[0xc];
    s32 w20;
    s32 *p24;
    s32 w28;
    s32 w2c;
    s32 w30;
    u8 pad34[4];
    s8 b38;
    u8 b39;
    u8 b3a;
    u8 pad3b;
    s32 w3c;
    s8 b40;
    u8 b41;
    u8 b42;
    u8 pad43;
    s32 w44;
    s32 w48;
    s32 w4c;
    s8 b50;
    u8 b51;
    u8 b52;
    u8 pad53;
    s32 w54;
    s32 w58;
} O020E4558;

extern void sub_020e4810(void);
extern void func_arm9_020E478C(void);
extern O020E4558 *sub_02082320_r(Fn020E4558, s32);
extern void sub_020e4630(O020E4558 *);
extern u32 g_arm9_0212F9E4;
extern s32 g_arm9_021FA8C8;

void func_arm9_020E4558(s32 a, s32 *b, s32 c, s32 d, s32 e)
{
    O020E4558 *o = sub_02082320_r(sub_020e4810, 0x114);
    o->f10 = func_arm9_020E478C;
    o->w20 = a;
    o->p24 = b;
    o->w28 = c;
    o->w2c = d;
    o->w30 = e;
    o->w20 = 0;
    o->p24[0] = 0;
    o->b38 = -1;
    o->b39 = 0xff;
    o->b3a = 0;
    o->w3c = -1;
    o->b40 = -1;
    o->b41 = 0xff;
    o->b42 = 0;
    o->w44 = -1;
    o->w48 = -1;
    o->w4c = -1;
    o->b50 = -1;
    o->b51 = 0xff;
    o->b52 = 0;
    o->w54 = -1;
    o->w58 = 0;
    g_arm9_0212F9E4 = 0;
    sub_020e4630(o);
    g_arm9_021FA8C8 = sub_020824b8((u8 *)o);
}
