#include "types.h"

extern u8 *data_02253A3C;
extern u16 data_0224F870[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_02230d20();
extern void sub_02230adc(void);
extern void sub_0224cc74(s32, void *);
extern void func_ov03_02231990(void);

void func_ov03_022319B0(s32 a)
{
    s32 arr[2];
    s32 v;
    s32 lim;

    sub_0224a320((void *)*(s32 *)(data_02253A3C + 0xfc), 0, &arr[0], &arr[1]);
    v = arr[1] - 0xc;
    arr[1] = v;
    lim = data_0224F870[1];
    if (v > lim) {
        sub_02230d20(data_02253A3C[0x11d], 4, v);
        return;
    }
    sub_02230d20(data_02253A3C[0x11d], 4, lim);
    sub_02230adc();
    sub_0224cc74(a, func_ov03_02231990);
}
