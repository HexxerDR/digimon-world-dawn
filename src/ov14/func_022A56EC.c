#include "types.h"
#include "ov14_z.h"

void func_ov14_022A56EC(s32 mode)
{
    u8 *p = (u8 *)func_ov14_022A5570();
    if (mode == 1) {
        *(s32 *)(p + 0x2c) = 0;
        sub_020cfc44(*(s32 *)(p + 0x3c), 3, 1, 1);
        sub_020cfc44(*(s32 *)(p + 0x3c), 4, 3, 1);
        sub_020cfd94(*(s32 *)(p + 0x3c), 1);
        sub_020cfd94(*(s32 *)(p + 0x3c), 2);
        return;
    }
    if (mode != 2) {
        return;
    }
    *(s32 *)(p + 0x2c) = 1;
    sub_020cfc44(*(s32 *)(p + 0x3c), 3, 0, -1);
    sub_020cfc44(*(s32 *)(p + 0x3c), 4, 2, -1);
    sub_020cfd04(*(s32 *)(p + 0x3c), 1);
    sub_020cfd04(*(s32 *)(p + 0x3c), 2);
}
