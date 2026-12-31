#include "types.h"
#include "arm9_ca.h"

extern void sub_0207d320(u16, u16);
extern void sub_0207d358(u16, u16);

void func_arm9_020447DC(u8 *p)
{
    u16 h = func_arm9_02049800((s32)p);
    if (*(u16 *)(p + 0x20) != 0xffff) {
        sub_0207d320(*(u16 *)(p + 0x20), h);
    }
    if (*(u16 *)(p + 0x22) != 0xffff) {
        sub_0207d358(*(u16 *)(p + 0x22), h);
    }
}
