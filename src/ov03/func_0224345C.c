#include "types.h"
#include "ov03_hb.h"

extern s32 *data_02253B3C;
extern u8 data_0224335C[];
extern s32 *sub_0224bb24(s32, s32);
extern void sub_020074f0(void *, void *, s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);

void func_ov03_0224345C(void *src)
{
    s32 *b = sub_0224bb24(0x608, 4);
    data_02253B3C = b;
    sub_020074f0(src, b + 1, 0x600);
    *data_02253B3C = sub_0224cd08(1, data_0224335C, 0, 0x78);
}
