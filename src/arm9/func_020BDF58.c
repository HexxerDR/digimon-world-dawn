#include "types.h"

extern u8 data_0212CCC8[];
extern u8 data_0212CCD0[];
void sub_02019ad4(void *, void *, s32, s32);
void sub_020c1470(void *);

s32 func_arm9_020BDF58(s32 *a, s32 *b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h)
{
    void (*fp)(s32 *, s32 *, s32, s32, s32, s32, s32);

    if (a == 0) {
        sub_02019ad4(data_0212CCC8, data_0212CCD0, 0, 0x160);
    }
    if (a == 0) {
        return 1;
    }
    if (h != 0) {
        fp = (void (*)(s32 *, s32 *, s32, s32, s32, s32, s32))a[10];
    } else {
        fp = (void (*)(s32 *, s32 *, s32, s32, s32, s32, s32))a[11];
    }
    if (fp == 0) {
        return 1;
    }
    if (g == 0 || f == 0) {
        f = 0;
        g = 0;
    }
    a[7]++;
    if (b != 0) {
        b[9]++;
    }
    fp(a, b, c, d, e, f, g);
    a[7]--;
    if (b != 0) {
        b[9]--;
    }
    if (a[5] != 0 && a[7] == 0) {
        sub_020c1470(a);
        return 0;
    }
    return 1;
}
