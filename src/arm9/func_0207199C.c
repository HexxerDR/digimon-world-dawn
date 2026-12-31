#include "types.h"
#include "arm9_j.h"

extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);
extern u8 g_arm9_0217EB0C[];

void func_arm9_0207199C(s16 idx)
{
    u8 *p;
    p = g_arm9_0217EB0C + idx * 0x68;
    if (!(p[1] & 1)) {
        return;
    }
    if (*(u16 *)(p + 0x14) & 1) {
        sub_0207ad14(*(u32 *)(p + 0x8));
    } else {
        sub_0207ac54(*(u32 *)(p + 0x8));
    }
}
