#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family: byte copy. */
void func_ov03_0222B63C(u8 *dst, const u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}
