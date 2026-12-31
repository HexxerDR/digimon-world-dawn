#include "types.h"

extern u8 *sub_02244ca8(s32);

s32 func_ov03_0223D54C(s32 a)
{
    u8 *p;
    s32 r;

    p = sub_02244ca8(a);
    r = 1;
    switch (a) {
    case 7:
        if (p[0xf5] == 0) {
            r = 0;
        }
        break;
    case 0:
    case 1:
        if ((u8)(p[0xe7] + 0xff) <= 1) {
            r = 0;
        }
        break;
    case 4:
    case 5:
    case 6:
        if (p[0xf5] != 0) {
            r = 0;
        }
        break;
    case 9:
    case 10:
        if (p[0xf6] != 0) {
            r = 0;
        }
        break;
    default:
        break;
    }
    return r;
}
