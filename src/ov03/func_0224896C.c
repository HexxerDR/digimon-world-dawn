#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B88;
extern u8 data_02248810[];
extern void sub_02248dd8(s32);
extern s32 sub_02011fcc(void *, void *, u16, void *, u16, s32);
extern void sub_02248db8(void);

s32 func_ov03_0224896C(void)
{
    s32 v;
    u8 *p;
    u16 a5;
    s32 r;

    v = *(s32 *)(data_02253B88 + 0x40);
    if ((u32)(v - 4) <= 2) {
        return 1;
    }
    sub_02248dd8(4);
    p = data_02253B88;
    a5 = (u16)*(u32 *)(p + 0x12a0);
    r = sub_02011fcc(data_02248810, p + 0x1060, (u16)*(u32 *)(p + 0x12a4), p + 0xf80, a5, 1);
    if (r == 2) {
        return 1;
    }
    sub_02248db8();
    return 0;
}
