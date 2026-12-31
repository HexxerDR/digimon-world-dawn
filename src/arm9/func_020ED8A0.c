#include "types.h"
#include "arm9_cb.h"

extern void sub_020cd630_r(u8 *, s32);

typedef struct {
    u8 pad0[0x28];
    u8 *w28;
    u8 pad2c[0x18];
    s32 w44;
    u8 pad48[0x1c];
    u32 w64;
} O020ED8A0;

void func_arm9_020ED8A0(O020ED8A0 *o)
{
    s32 *p = (s32 *)o->w44;
    u32 s = o->w64;

    sub_020CD744(p[0]);
    sub_020309B4(p[0]);
    switch (s) {
    case 0:
        break;
    case 1:
        sub_02033000(p[0]);
        break;
    case 2:
        sub_020cd630_r(o->w28, p[0]);
        break;
    case 3:
        sub_020cd630_r(o->w28 + 0x78, p[0]);
        break;
    case 4:
        sub_020cd630_r(o->w28 + 0xf0, p[0]);
        break;
    case 5:
        sub_020cd630_r(o->w28 + 0x168, p[0]);
        break;
    case 6:
        break;
    }
}
