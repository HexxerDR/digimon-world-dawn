#include "types.h"

extern u8 data_02251538[];

s32 func_02228020(void *p, s32 y, s32 n);

s32 func_ov03_02228EC4(s32 x, s32 y)
{
    s32 res = 0;
    s32 i = 0;
    s32 found = 0;

    for (i = 0; i < 6; i++) {
        if (data_02251538[i] != 0) {
            found = 1;
            break;
        }
    }
    if (found != 0) {
        if (func_02228020(data_02251538, y, 6) != 0) {
            res = 1;
        }
    } else {
        if (x != 0x1000) {
            res = 2;
        }
    }
    return res;
}
