#include "types.h"

s32 sub_02052420(s32, u16);

u16 func_arm9_020804BC(s32 a, u16 *p)
{
    s32 i;
    u16 total;
    u16 v;
    u16 r;
    if (p == 0) {
        return 0;
    }
    total = 0;
    for (i = 0; i < 0x20; i++) {
        v = p[i];
        if (v == 0xffff || v == 0xfffd) {
            break;
        }
        total = total + sub_02052420(a, v);
    }
    r = total % 8;
    total /= 8;
    if (r != 0) {
        total = total + 1;
    }
    return total;
}




