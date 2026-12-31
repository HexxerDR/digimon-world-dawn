#include "types.h"

extern s32 sub_020497b0(u8 *, s16);
extern void func_arm9_0203EC50(void *);
extern s16 g_arm9_0214B048[];

void func_arm9_02042014(u8 *p)
{
    s16 k = *(u16 *)(*(u8 **)(p + 0x18) + 2) & 0xfff;
    s32 r = sub_020497b0(p, *(s16 *)(*(u8 **)(p + 0x18) + 4));
    if (r == g_arm9_0214B048[k + 0x7ff7]) {
        *(u16 **)(p + 0x18) = *(u16 **)(p + 0x18) + **(u16 **)(p + 0x18);
        func_arm9_0203EC50(p);
    } else {
        *(s32 *)(p + 0x18) += 6;
    }
}
