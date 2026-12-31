#include "types.h"

s32 func_ov03_02228020(const u8 *a, const u8 *b, s32 n) {
    s32 r = 0;
    goto test;
    do {
        a++;
        b++;
    test:
        if (n-- <= 0) {
            break;
        }
        r = *a - *b;
    } while (r == 0);
    return r;
}
