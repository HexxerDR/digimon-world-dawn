#include "types.h"

extern u8 data_02253B10;
extern u8 *data_02253B14;
extern void sub_02243320(s32, s32, s32);
extern s32 sub_02244850(void);
extern void sub_0224a4d8(s32, s32, s32, s32);

void func_ov03_0224045C(void)
{
    u8 a[4] = {3, 4, 5, 7};
    u8 b[4] = {10, 9, 11, 6};
    s32 m;

    if (data_02253B10 > 3) {
        return;
    }
    sub_02243320(*(s32 *)data_02253B14, a[data_02253B10], a[data_02253B10]);
    if (data_02253B10 == 3) {
        return;
    }
    m = sub_02244850();
    if (m > 2) {
        m = 3;
    }
    sub_0224a4d8(*(s32 *)(data_02253B14 + data_02253B10 * 4 + 4), -1, 0, b[m]);
}
