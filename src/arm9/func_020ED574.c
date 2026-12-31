#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x44];
    s32 w44;
    s32 w48;
    u8 pad4c[0x14];
    u32 w60;
    u32 w64;
} O020ED574;

extern s32 sub_020eb31c_r(O020ED574 *, s32);

s32 func_arm9_020ED574(O020ED574 *o)
{
    s32 t;
    s32 a;
    s32 b;

    a = sub_020eb31c_r(o, o->w44);
    b = sub_020eb31c_r(o, o->w48);
    if (a == b) {
        return 1;
    }
    if (b != -1) {
        return 0;
    }
    switch (o->w64) {
    case 0:
        break;
    case 1:
        t = 4;
        break;
    case 2:
        t = 0;
        break;
    case 3:
        t = 1;
        break;
    case 4:
        t = 2;
        break;
    case 5:
        t = 3;
        break;
    case 6:
        t = 5;
        break;
    }
    if (a == t) {
        return 1;
    }
    return 0;
}

