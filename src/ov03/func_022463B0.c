#include "types.h"

extern u8 *data_02253B64;
extern u8 data_022501D0[];
extern u8 data_022501B8[];
extern u16 data_02250238[];
extern u16 data_0225023A[];
extern u32 *sub_0224a620(s32, s32);
extern void sub_0224a9d0(s32, s32, s32);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224a358(s32, s32, s32);

void func_ov03_022463B0(s32 a)
{
    u8 *p;
    u8 *q;
    s32 v;
    sub_0224a9d0(0, (data_022501D0 + data_02253B64[0x1c] * 2)[a] + 1, (s32)sub_0224a620(*(s32 *)(data_02253B64 + 8 + a * 4), 0));
    p = data_02253B64;
    q = (u8 *)data_022501B8 + p[0x1c] * 2;
    v = q[a];
    sub_0224a3cc(*(s32 *)(p + 8 + a * 4), -1,
                 *(u16 *)((u8 *)data_02250238 + p[0x1c] * 8 + v * 4),
                 *(u16 *)((u8 *)data_0225023A + p[0x1c] * 8 + v * 4));
    sub_0224a358(*(s32 *)(data_02253B64 + 8 + a * 4), -1, 0);
}
