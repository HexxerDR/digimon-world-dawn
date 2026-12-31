#include "types.h"
#include "arm9_d.h"

typedef struct { s16 x; s16 y; s16 w; s16 h; } R02050ACC;

R02050ACC func_arm9_02050ACC(R02050ACC r, s32 mode)
{
    s32 v;
    s32 a;
    s32 cx;

    switch (mode) {
    case 1:
        if (r.y > 0x60) {
            v = (s16)(r.y / 8 - 11);
        } else {
            v = (s16)((r.y + r.h) / 8 + 3);
        }
        break;
    case 2:
        if (r.y + r.h < 0x68) {
            v = (s16)((r.y + r.h) / 8 + 3);
        } else {
            v = (s16)(r.y / 8 - 11);
        }
        break;
    case 0:
    case 3:
    default:
        if (r.y + r.h / 2 > 0x60) {
            v = (s16)(r.y / 8 - 11);
        } else {
            v = (s16)((r.y + r.h) / 8 + 3);
        }
        break;
    }
    cx = r.x + r.w / 2;
    a = (s16)(cx / 8 - 11);
    if (v > 0x10) {
        v = 0x10;
    }
    if (v < 1) {
        v = 1;
    }
    if (a > 7) {
        a = 7;
    }
    if (a < 0) {
        a = 0;
    }
    r.x = a;
    r.h = r.y + r.h / 2;
    r.y = v;
    r.w = cx;
    return r;
}
