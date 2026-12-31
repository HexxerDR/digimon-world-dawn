#include "types.h"
#include "ov03_hb.h"

extern void sub_0223ca04(void);
extern u8 *sub_02244ca8(void);
extern s32 sub_02000d98(s32, s32);
extern u8 data_02253AE4;
extern u16 data_02253AF0;
extern u8 data_02253AEC;
extern u8 data_0224FE34[];

void func_ov03_0223C938(void)
{
    s32 r2;
    u8 *p;
    if ((u8)(data_02253AE4 + 0xf5) <= 2) {
        sub_0223ca04();
        return;
    }
    p = sub_02244ca8();
    r2 = data_02253AEC + sub_02000d98(data_02253AF0, 0x1d);
    switch (r2) {
    case 2:
        if (p[0xf5] != 0) {
            data_02253AE4 = 2;
        } else {
            data_02253AE4 = 3;
        }
        break;
    case 6:
        if (p[0xf6] != 0) {
            data_02253AE4 = 7;
        } else {
            data_02253AE4 = 8;
        }
        break;
    default:
        data_02253AE4 = data_0224FE34[r2];
        break;
    }
    sub_0223ca04();
}
