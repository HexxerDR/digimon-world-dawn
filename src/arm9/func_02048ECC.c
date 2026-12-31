#include "types.h"
#include "arm9_ca.h"

extern s16 sub_020497b0(u8 *, s16);
extern s32 sub_02030640(u8);

void func_arm9_02048ECC(u8 *p)
{
    s16 a = sub_020497b0(p, *(s16 *)(*(u8 **)(p + 0x18) + 2));
    s32 b = sub_020497b0(p, *(s16 *)(*(u8 **)(p + 0x18) + 4));
    s16 c = sub_02030640(a);
    if (b <= c) {
        *(u8 **)(p + 0x18) = *(u8 **)(p + 0x18) + 6;
    } else {
        u16 *q = *(u16 **)(p + 0x18);
        *(u16 **)(p + 0x18) = q + q[0];
    }
}
