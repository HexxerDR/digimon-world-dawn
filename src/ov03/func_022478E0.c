#include "types.h"
#include "ov03_hb.h"

extern void sub_02246fc8(s32);
extern s32 sub_020166c4(s32);
extern s32 sub_0224780c(s32);
extern void sub_02006fdc(void);

void func_ov03_022478E0(s32 a, s32 b)
{
    sub_02246fc8(2);
    if (sub_020166c4(b) != 0) {
        sub_02246fc8(7);
        return;
    }
    if (sub_0224780c(a) != 0) {
        return;
    }
    sub_02006fdc();
}
