#include "types.h"

u8 *func_arm9_020C8448(u8 *a, u16 x)
{
    u8 *node;
    u8 *b;
    u16 lo;
    u16 hi;

    b = *(u8 **)a;
    node = *(u8 **)(b + 0xc);
    while (node != 0) {
        lo = *(u16 *)node;
        if (lo <= x) {
            hi = *(u16 *)(node + 2);
            if (x <= hi) {
                return (u8 *)(node + 8) + (x - lo) * *(u16 *)(a + 0xa);
            }
        }
        node = *(u8 **)(node + 4);
    }
    return b + 4;
}
