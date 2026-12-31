#include "types.h"

extern void sub_02248db8(s32);
extern void sub_02248dd8(s32);
extern s32 sub_022482d8(s32);
extern void (*data_02253B84)(s32, void *, s32, s32);
extern u8 *data_02253B88;
extern u8 data_022513C8[];

void func_ov03_022481FC(u8 *s)
{
    s32 r;
    u16 ha;
    u8 *g;
    u16 h8;

    if (*(u16 *)(s + 2) != 0) {
        sub_02248db8(*(u16 *)(s + 2));
        sub_02248dd8(9);
        return;
    }
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, data_022513C8, *(u16 *)(s + 8), *(u16 *)(s + 0xa));
    }
    ha = *(u16 *)(s + 0xa);
    g = data_02253B88;
    h8 = *(u16 *)(s + 8);
    if (*(u16 *)(g + 0x5e) > ha) {
        *(u16 *)(g + 0x5e) = (u16)ha;
        *(u16 *)(data_02253B88 + 0x60) = (u16)(1 << (h8 - 1));
    } else if (*(u16 *)(g + 0x5e) == ha) {
        *(u16 *)(g + 0x60) = (u16)(*(u16 *)(g + 0x60) | (1 << (h8 - 1)));
    }
    r = sub_022482d8((u16)(h8 + 1));
    if (r == 0x18) {
        sub_02248dd8(7);
        return;
    }
    if (r == 2) {
        return;
    }
    sub_02248dd8(9);
}
