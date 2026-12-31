#include "types.h"

s32 func_arm9_02080D48(u8 *p)
{
    s32 dx;
    s32 dy;
    s32 ret;

    if (*(u16 *)(p + 4) != 0) {
        dx = (s16)(*(u16 *)(p + 0x14) - *(u16 *)(p + 0x48));
        dy = (s16)(*(u16 *)(p + 0x16) - *(u16 *)(p + 0x4a));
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
