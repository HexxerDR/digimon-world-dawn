#include "types.h"

extern u32 sub_02093B38(void);
extern void sub_02093c18(void);
extern s32 sub_02094ec0(s32);
extern void sub_02093b4c(s32);

s32 func_arm9_02093DF0(void)
{
    u8 v;

    v = (u8)sub_02093B38();
    if (v == 0 || v == 0x12) {
        sub_02093c18();
        return 1;
    }
    sub_02094ec0((s32)&v);
    sub_02093b4c(v);
    return 0;
}
