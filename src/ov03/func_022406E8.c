#include "types.h"

extern u8 data_02253B10;
extern u16 data_0224FF48[];
extern u16 data_0224FF4A[];
extern u8 *data_02253B14;
extern u32 *sub_0224a620(s32, s32);
extern void sub_0224a9d0(s32, s32, s32);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224a358(s32, s32, s32);

void func_ov03_022406E8(void)
{
    s32 r4;
    s32 e;
    u32 *p;
    u16 a;
    u16 b;

    r4 = (s32)data_02253B10 - 4;
    e = *(s32 *)(data_02253B14 + 0x10 + (r4 << 2));
    p = sub_0224a620(e, 0);
    sub_0224a9d0(0, 0x32, (s32)p);

    a = data_0224FF48[(r4 + 3) * 2];
    b = data_0224FF4A[(r4 + 3) * 2];
    e = *(s32 *)(data_02253B14 + 0x10 + (r4 << 2));
    sub_0224a3cc(e, -1, a, b);

    e = *(s32 *)(data_02253B14 + 0x10 + (r4 << 2));
    sub_0224a358(e, -1, 3);
}

