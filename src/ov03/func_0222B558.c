#include "types.h"

/* Thumb. Writes byte v as two uppercase hex digits at dst, NUL-terminates, returns the number of digits written. */
s32 func_ov03_0222B558(u8 *dst, s8 v) {
    u8 b;
    u8 *p;
    s32 i;
    s32 d;
    s32 lo;

    b = v;
    p = dst;
    d = (b & 0xF0) >> 4;
    i = 0;
    lo = b & 0xF;
    do {
        if (d <= 9) {
            *p++ = d + 0x30;
        } else {
            *p++ = d + 0x37;
        }
        d = lo;
        i++;
    } while (i < 2);
    *p = 0;
    return p - dst;
}
