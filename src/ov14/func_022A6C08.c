#include "types.h"
#include "ov14_z.h"

void func_ov14_022A6C08(s32 mode)
{
    u8 *p = (u8 *)func_ov14_022A6AF8();
    if (p == NULL) {
        return;
    }
    if (mode == 1) {
        *(s32 *)(p + 0x2c) = 0;
        sub_020cfd94(*(s32 *)(p + 0x34), 1);
        sub_020cfd94(*(s32 *)(p + 0x34), 2);
        return;
    }
    if (mode != 2) {
        return;
    }
    *(s32 *)(p + 0x2c) = 1;
    sub_020cfd04(*(s32 *)(p + 0x34), 1);
    sub_020cfd04(*(s32 *)(p + 0x34), 2);
}
