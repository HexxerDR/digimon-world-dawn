#include "types.h"

extern u8 *data_022539E8;
extern u8 data_0224F79C[];
extern u16 data_0224F7A4[];
extern u16 data_0224F794[];
extern u8 data_0224F7BC[];
extern void sub_0224a3cc(s32, s32, s32, s32);

void func_ov03_0222F71C(s32 a)
{
    u8 *p;
    s32 n;
    s32 r7;
    s32 i;
    s32 idx;

    p = data_022539E8;
    idx = p[0x17];
    n = data_0224F79C[idx];
    r7 = a + data_0224F7A4[1];
    r7 = r7 - data_0224F794[1];
    sub_0224a3cc(*(s32 *)(p + 8), -1, data_0224F794[0], a);
    for (i = 0; i < n; i++) {
        p = data_022539E8;
        sub_0224a3cc(((s32 *)p)[i], -1,
                     data_0224F7A4[(data_0224F7BC + p[0x17] * 2)[i] * 2], r7);
    }
}
