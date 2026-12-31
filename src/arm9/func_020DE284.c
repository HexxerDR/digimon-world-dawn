#include "types.h"

void sub_020de184(s32, u32, s32, s32);

void func_arm9_020DE284(s32 a, u32 sel, s32 c, s32 d)
{
    s32 f;

    switch (sel) {
    case 1:
        f = 0;
        break;
    case 0:
        f = 0;
        break;
    case 2:
        f = 1;
        break;
    case 3:
        f = 1;
        break;
    case 4:
        f = 1;
        break;
    case 5:
        f = 1;
        break;
    case 6:
        f = 1;
        break;
    default:
        f = 0;
        break;
    }
    if (f != 0) {
        sub_020de184(a, sel, c, d);
    }
}
