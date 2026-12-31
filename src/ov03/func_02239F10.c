#include "types.h"

typedef volatile s32 vs32;

extern s32 sub_02000d98(s32, s32);
extern void sub_02243afc(s32, s32, s32, s32, s32);
extern u8 *data_02253AD4;
extern u16 data_02253AD0;

void func_ov03_02239F10(void)
{
    s32 r4;
    u32 v;
    s32 y;
    s32 x;

    x = 0;
    *(u16 *)(data_02253AD4 + 0x40) = (u16)((data_02253AD4[0x51] - 4) * 0x1c);
    v = data_02253AD4[0x51];
    if (v <= 4) {
    r4 = 0;
        data_02253AD4[0x53] = 0;
    } else if (v <= 8) {
        data_02253AD4[0x53] = 0x1f;
        r4 = 1;
    } else {
        data_02253AD4[0x53] = 0x37;
        r4 = 2;
    }
    if (r4 != 0) {
        x = sub_02000d98(data_02253AD0 * data_02253AD4[0x53], *(u16 *)(data_02253AD4 + 0x40));
    }
    sub_02243afc(r4, 0x55, 0xec, 0x3f, x);
}

