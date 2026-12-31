#include "types.h"

/* Thumb, CodeWarrior 1.2 family. Fills buf for half of a2 with index bytes XORed with key bytes from a0 % n. */

void func_ov03_0222817C(s32 a0, s8 *buf, s32 a2, s8 *key, s32 n) {
    s32 n2 = a2 / 2;
    s32 k = a0 % n;
    s32 i;
    for (i = 0; i < n2; i++) {
        buf[i] = (s8)i;
        buf[i] ^= key[k++];
        if (k >= n) {
            k = 0;
        }
    }
}
