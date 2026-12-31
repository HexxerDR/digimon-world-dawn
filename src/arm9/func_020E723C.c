#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x24];
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
} O020E723C;

extern u8 g_arm9_0212FC60[];

void func_arm9_020E723C(s32 a)
{
    O020E723C *o = (O020E723C *)sub_020e706c();

    if (o == 0) {
        return;
    }
    o->w2c = a;
    switch (o->w24) {
    case 0:
    case 1:
        sub_020cf7c0(o->w30, 2);
        o->w24 = 2;
        break;
    case 2:
        break;
    }
    if (o->w28 > 0 && o->w28 < 0xb) {
        sub_020cfc44(o->w30, 0, g_arm9_0212FC60[o->w28], -1);
    }
    if (o->w2c > 0 && o->w2c < 0xb) {
        sub_020cfc44(o->w30, 1, g_arm9_0212FC60[o->w2c], -1);
    }
}


