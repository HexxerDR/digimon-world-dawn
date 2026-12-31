#include "types.h"
#include "arm9_j.h"

extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);
extern u8 g_0217EEE8[];

void func_arm9_0206E4C0(s16 idx)
{
    u8 *p;
    p = g_0217EEE8 + idx * 0xd8;
    if (!(p[1] & 1)) {
        return;
    }
    if (*(u16 *)(p + 0x18) & 1) {
        sub_0207ad14(*(u32 *)(p + 0xc));
    } else {
        sub_0207ac54(*(u32 *)(p + 0xc));
    }
}
