#include "types.h"

extern s32 sub_02030b2c(s32);
extern s32 sub_020cd834(s32, s32);

s32 func_arm9_020EA420(s32 a, s32 b, u32 k)
{
    switch (k) {
    default:
    case 0:
        return 1;
    case 1:
        if (sub_02030b2c(a) != -1) {
            return 1;
        }
        break;
    case 2:
        if (sub_020cd834(a, b) == 0) {
            return 1;
        }
        break;
    case 3:
        if (sub_020cd834(a, b) == 1) {
            return 1;
        }
        break;
    case 4:
        if (sub_020cd834(a, b) == 2) {
            return 1;
        }
        break;
    case 5:
        if (sub_020cd834(a, b) == 3) {
            return 1;
        }
        break;
    case 6:
        if (sub_02030b2c(a) == -1) {
            if (sub_020cd834(a, b) == -1) {
                return 1;
            }
        }
        break;
    }
    return 0;
    return 0;
}
