#include "types.h"

extern u8 g_arm9_0212CCE0[];
extern u8 data_0212CCD0[];
void sub_02019ad4(void *, void *, s32, s32);
void sub_020c1470(void *);

s32 func_arm9_020BE544(s32 *a, s32 b, s32 c, s32 d)
{
    s32 *x8;
    void (*fp)(s32 *, s32, s32, s32);

    if (a == 0) {
        sub_02019ad4(g_arm9_0212CCE0, data_0212CCD0, 0, 0x69);
    }
    if (a == 0) {
        return 1;
    }
    a[6] = b;
    if (a[10] == 0) {
        return 1;
    }
    if (d == 0 || c == 0) {
        c = 0;
        d = 0;
    }
    a[9]++;
    x8 = (s32 *)a[2];
    x8[7]++;
    fp = (void (*)(s32 *, s32, s32, s32))a[10];
    fp(a, b, c, d);
    a[9]--;
    x8 = (s32 *)a[2];
    x8[7]--;
    x8 = (s32 *)a[2];
    if (x8[5] != 0 && x8[7] == 0) {
        sub_020c1470(x8);
        return 0;
    }
    return 1;
}
