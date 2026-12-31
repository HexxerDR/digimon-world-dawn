#include "types.h"
#include "arm9_j.h"

extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);
extern u8 g_arm9_0213D91C[];

void func_arm9_0203BAB0(s16 idx)
{
    u8 *p;
    p = g_arm9_0213D91C + idx * 0x114;
    if (!(p[1] & 1)) {
        return;
    }
    if (*(u16 *)(p + 0x1a) & 1) {
        sub_0207ad14(*(u32 *)(p + 0xc));
    } else {
        sub_0207ac54(*(u32 *)(p + 0xc));
    }
}
