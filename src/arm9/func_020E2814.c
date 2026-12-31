#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad14[8];
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    s32 w34;
    s32 w38;
    s32 w3c;
    s32 w40;
    s32 w44;
} O020E2814;

extern s32 *sub_020d9d14(void);
extern void sub_020e2988(void);
extern void sub_020e296c(void);
extern void sub_020e28c0(void *);
extern s32 g_arm9_021FA8B4;

void func_arm9_020E2814(void)
{
    O020E2814 *o;
    if (sub_020d9d14() == 0) {
        return;
    }
    if (*sub_020d9d14() != 1) {
        return;
    }
    o = (O020E2814 *)sub_02082320((char *)sub_020e2988, 0x110);
    o->f10 = sub_020e296c;
    o->w1c = 0;
    o->w20 = 0;
    o->w24 = 0;
    o->w28 = -1;
    o->w2c = 0;
    o->w30 = 0;
    o->w34 = 0;
    o->w38 = 0;
    o->w3c = 0;
    o->w40 = 0;
    o->w44 = 0;
    sub_020e28c0(o);
    g_arm9_021FA8B4 = sub_020824b8((u8 *)o);
}
