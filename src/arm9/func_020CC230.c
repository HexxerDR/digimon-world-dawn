#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020cc220(s32);

s32 func_arm9_020CC230(s32 x, s32 want)
{
    s32 c;
    s32 r;
    for (;;) {
        if (x < 0x41) c = 0;
        else if (x < 0x61) c = 1;
        else if (x < 0xa8) c = 2;
        else if (x < 0x120) c = 3;
        else if (x < 0x191) c = 4;
        else if (x < 0x1f6) c = 5;
        if (c == want) {
            break;
        }
        r = sub_020cc220(x);
        if (r == -1) {
            break;
        }
        x = r;
    }
    return x;
}