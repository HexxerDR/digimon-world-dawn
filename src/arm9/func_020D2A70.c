#include "types.h"

extern void sub_0204b934(u8, u16);
extern void sub_0204b99c(u8, u16);
extern void sub_0204a8e0(s32, s32, s32, s32, s32, s32);
extern void sub_0204a984(s32, s32, s32, s32, s32, s32);
extern u16 g_arm9_0212EB34[][4];
extern u16 g_arm9_0212EB3C[];

void func_arm9_020D2A70(u32 flags, s32 idx)
{
    u32 s = (flags & 1) == 0;

    if (g_arm9_0212EB34[s][idx] == 0xffff) {
        return;
    }
    if ((flags & 1) != 0) {
        sub_0204b934(idx, g_arm9_0212EB34[0][idx]);
        g_arm9_0212EB34[0][idx] = 0xffff;
        sub_0204a8e0((u8)idx, 0, 0, 0x20, 0x18, 0);
    } else {
        sub_0204b99c(idx, g_arm9_0212EB3C[idx]);
        g_arm9_0212EB3C[idx] = 0xffff;
        sub_0204a984((u8)idx, 0, 0, 0x20, 0x18, 0);
    }
}
