#include "types.h"
#include "ov15_l.h"

s32 sub_02082478(s32);
void sub_0203e950(u8);

extern u32 data_022A57A0;

void func_ov15_022A5690(u8 param_1, u16 param_2) {
    u8 *p;
    if (data_022A57A0 == 0) {
        return;
    }
    p = (u8 *)sub_02082478(data_022A57A0);
    *(u32 *)(p + 0x1c) = 0x2710;
    *(u16 *)(p + 0x30) = param_2;
    p[0x32] = param_1;
    if (param_1 == 0xff) {
        return;
    }
    sub_0203e950(param_1);
}
