#include "types.h"

void func_arm9_0205227C(u16 *buf, s32 rows, s32 n, u32 c0)
{
    s32 i;
    s32 y;
    s32 j;
    s32 k;
    u16 t;
    u32 carry;

    for (i = 0; i < n; i++) {
        for (y = rows - 1; y >= 0; y--) {
            for (j = 0; j < 8; j++) {
                k = y * 16 + j * 2;
                t = (buf[k] >> 12) & 0xf;
                buf[k + 1] = (buf[k + 1] << 4) | t;
                if (y > 0) {
                    carry = (buf[(y - 1) * 16 + j * 2 + 1] >> 12) & 0xf;
                } else {
                    carry = c0;
                }
                buf[k] = (buf[k] << 4) | carry;
            }
        }
    }
}
