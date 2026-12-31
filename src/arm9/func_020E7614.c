#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad14[8];
    s32 w1c;
    u8 pad20[4];
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    u8 pad34[4];
    s32 w38;
    s8 b3c;
    u8 b3d;
    u8 pad3e[2];
    s32 w40;
    s32 w44;
} O020E7614;

extern void sub_0202eb88(s32);
extern void sub_0204e848(s32, s32);
extern void sub_020e77bc(void);
extern void sub_020e772c(void);
extern void sub_020e76c0(void *);
extern s32 g_arm9_021FA8DC;

void func_arm9_020E7614(void)
{
    O020E7614 *o;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    sub_0204e848(0, 1);
    o = (O020E7614 *)sub_02082320((char *)sub_020e77bc, 0x110);
    o->f10 = sub_020e772c;
    o->w24 = -1;
    o->w28 = -1;
    o->w2c = -1;
    o->w30 = -1;
    o->w1c = 0;
    o->b3c = -1;
    o->b3d = 0xff;
    o->w40 = -1;
    o->w44 = -1;
    o->w38 = -1;
    sub_020e76c0(o);
    g_arm9_021FA8DC = sub_020824b8((u8 *)o);
}
