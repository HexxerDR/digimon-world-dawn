#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Half-length XOR of signed bytes into the upper half of the buffer. */
s32 __aeabi_idivmod(s32, s32);

void func_ov03_02228150(s8 *a, u8 *b, s32 n) {
    s32 half = n / 2;
    s32 i;
    for (i = 0; i < half; i++) {
        b[half + i] ^= a[i];
    }
}
