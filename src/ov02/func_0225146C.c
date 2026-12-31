#include "types.h"

u16 func_ov02_0225146C(u8 *tbl, u16 target)
{
    u16 i = 0;
    u16 sum = 0;

    for (;;) {
        u16 v = *(u16 *)(tbl + i * 6 + 0x18);
        if (v == 0xFFFF) {
            return 0xFFFF;
        }
        sum = sum + v;
        if (target <= sum) {
            return i;
        }
        i++;
    }
}
