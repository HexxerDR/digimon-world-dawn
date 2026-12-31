#include "types.h"

extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern s32 sub_022326b0(s32, s32);
extern void sub_02232548(void);
extern void sub_0224cc74(s32, void *);
extern u8 *data_02253A40;
extern u16 data_0224FB4C[];
extern u8 data_022330EC[];

void func_ov03_0223310C(s32 p)
{
    s32 a;
    s32 b;
    s32 lim;

    sub_0224a320(*(void **)(data_02253A40 + 0x40), 0, &a, &b);
    b -= 0xc;
    lim = data_0224FB4C[1];
    if (b > lim)
    {
        sub_022326b0(4, b);
        return;
    }
    sub_022326b0(4, lim);
    sub_02232548();
    sub_0224cc74(p, data_022330EC);
}

