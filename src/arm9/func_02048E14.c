#include "types.h"

extern u32 sub_02080abc(void);
extern s32 sub_020497b0(u8 *, s16);
extern s32 sub_0202bf7c(u16);

void func_arm9_02048E14(u8 *p)
{
    u32 m = sub_02080abc();
    s32 r = sub_020497b0(p, *(s16 *)(*(u8 **)(p + 0x18) + 2));
    if ((m & r) != 0 || (*(u16 *)(p + 0x22) != 0xffff && sub_0202bf7c(*(u16 *)(p + 0x22)) == 1)) {
        *(u8 **)(p + 0x18) += 4;
    } else {
        u16 *q = *(u16 **)(p + 0x18);
        *(u16 **)(p + 0x18) = q + *q;
    }
}
