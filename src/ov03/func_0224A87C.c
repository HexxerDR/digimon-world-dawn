#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B94;
extern s32 sub_0224bb24(s32, s32);
extern s32 sub_0224ab98(s32, s32, s32);
extern s32 sub_0224c46c(void);
extern s32 sub_0224c4a0(s32, s32);
extern void sub_0224c3ac(s32, s32);
extern void sub_0224c3bc(s32, s32);

void func_ov03_0224A87C(void)
{
    s32 i;
    s32 o;

    data_02253B94 = (u8 *)sub_0224bb24(0x450, 4);
    i = 0;
    o = 0;
    do {
        *(s32 *)(data_02253B94 + o + 0x224) = sub_0224ab98(0x20, (s32)(data_02253B94 + o), 0x10);
        *(s32 *)(data_02253B94 + o + 0x220) = sub_0224c46c();
        *(s32 *)(data_02253B94 + o + 0x208) = sub_0224c4a0(i, 0x40);
        *(s32 *)(data_02253B94 + o + 0x218) = sub_0224c4a0(i, 0x7f) + 8;
        sub_0224c3ac(*(s32 *)(data_02253B94 + o + 0x220), (s32)(data_02253B94 + o + 0x200));
        sub_0224c3bc(*(s32 *)(data_02253B94 + o + 0x220), (s32)(data_02253B94 + o + 0x210));
        o += 0x228;
        i++;
    } while (i < 2);
}
