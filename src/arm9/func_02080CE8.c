#include "types.h"

s32 func_arm9_02080CE8(u8 *p) {
    s32 dx;
    s32 dy;
    s32 ret;
    if (*(u16 *)(p + 2) != 0) {
        dx = (s16)(*(u16 *)(p + 0x14) - *(u16 *)(p + 0x3c));
        dy = (s16)(*(u16 *)(p + 0x16) - *(u16 *)(p + 0x3e));
        ret = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx <= 8) {
            if (dy < 0) {
                dy = -dy;
            }
            if (dy <= 8) {
                ret = 1;
            }
        }
        return ret;
    }
    return 0;
}
