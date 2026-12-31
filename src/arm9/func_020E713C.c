#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x24];
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
} O020E713C;

extern u8 g_arm9_0212FC60[];

void func_arm9_020E713C(s32 a)
{
    O020E713C *o = (O020E713C *)sub_020e706c();

    if (o == 0) {
        return;
    }
    o->w28 = a;
    switch (o->w24) {
    case 0:
        sub_020cf7c0(o->w30, 1);
        o->w24 = 1;
        break;
    case 1:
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

