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
    s8 b34;
    u8 b35;
    u8 pad36[2];
    s32 w38;
    s32 w3c;
    s32 w40;
    s32 w44;
    s32 w48;
} O020EB360;

extern void sub_020eb8d8(void);
extern void sub_020eb8bc(void);
extern void sub_020eb894(void *);
extern s32 g_arm9_021FA8E8;

void func_arm9_020EB360(s32 a, s32 b, s32 c, s32 d)
{
    O020EB360 *o = (O020EB360 *)sub_02082320((char *)sub_020eb8d8, 0x110);
    o->f10 = sub_020eb8bc;
    o->w1c = d;
    o->w24 = a;
    o->w28 = b;
    o->w2c = c;
    o->b34 = o->w30 = -1;
    o->b35 = 0xff;
    o->w38 = 0;
    o->w3c = o->w40 = -1;
    o->w44 = 0;
    o->w48 = 0;
    sub_020eb894(o);
    g_arm9_021FA8E8 = sub_020824b8((u8 *)o);
}


