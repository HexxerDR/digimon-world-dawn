#include "types.h"

extern u8 g_arm9_02133E38[];

void sub_020005e0(void *src, void *dst, u32 ctl);
s32 sub_02003c48(void);

void func_arm9_02018CC4(void)
{
    s32 zero = 0;
    sub_020005e0(&zero, g_arm9_02133E38, 0x5000001);
    *(u16 *)(g_arm9_02133E38 + 2) = (u16)sub_02003c48();
}
