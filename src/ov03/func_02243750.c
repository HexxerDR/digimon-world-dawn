#include "types.h"

extern u8 *data_02253B48;

s32 sub_02000d98(u16, s32);
void sub_02244d70(s32);
void sub_02244d4c(s32, s32);

void func_ov03_02243750(s32 a0)
{
    s32 d;
    s32 x;
    s32 y;

    d = data_02253B48[0x1a] - a0;
    if (d < 0) {
        d = -d;
    }
    if (d < 2) {
        x = 0;
    } else if (d >= 6) {
        x = 0x7f;
    } else {
        x = sub_02000d98(0x7f, 6 - d);
    }
    sub_02244d70(x);
    if (d < 2) {
        y = -0x100;
    } else if (d >= 6) {
        y = 0x100;
    } else {
        y = sub_02000d98(0x200, 6 - d) - 0x100;
    }
    sub_02244d4c(0xffff, y);
}
