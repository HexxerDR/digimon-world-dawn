#include "types.h"

extern void sub_020075bc(u8 *, void *, s32);
extern void sub_0204cc5c(s16, s32);

void func_arm9_0204D36C(u8 *base, u8 *c)
{
    u16 ta[16];
    u16 tb[16];
    u16 tc[16];
    u16 *a;
    u16 *b;
    u16 *d;
    s32 i;
    s32 j;

    a = (u16 *)base + *(s16 *)(c + 8);
    b = (u16 *)(base + 0x2400) + *(s16 *)(c + 8);
    d = (u16 *)(base + 0x4800) + *(s16 *)(c + 8);
    for (i = *(s16 *)(c + 0xa) - 1; i >= 0; i--) {
        j = i - *(s16 *)(c + 0x10);
        if (j < 0) {
            j += *(s16 *)(c + 0xa);
        }
        ta[j] = a[i];
        tb[j] = b[i];
        tc[j] = d[i];
    }
    sub_020075bc((u8 *)ta, a, *(s16 *)(c + 0xa) * 2);
    sub_020075bc((u8 *)tb, b, *(s16 *)(c + 0xa) * 2);
    sub_020075bc((u8 *)tc, d, *(s16 *)(c + 0xa) * 2);
    sub_0204cc5c(*(s16 *)(c + 8), (s32)base);
}
