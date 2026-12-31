#include "types.h"
#include "arm9_ca.h"

extern void sub_0202e550(u8 *);

void func_arm9_0202CB34(void)
{
    u8 *p;

    if (func_arm9_020537C8(1) == 0) {
        return;
    }
    p = (u8 *)func_arm9_02082478(g_02134A40[4]);
    if (p == 0) {
        return;
    }
    if (*(s8 *)(p + 0x3e) != -1) {
        if ((*(u16 *)(p + 0x28) & 4) != 0) {
            sub_0204d030(*(s8 *)(p + 0x3e));
        } else {
            sub_0204d044(*(s8 *)(p + 0x3e));
        }
    }
    if (*(s32 *)(p + 0x34) != 0xffff) {
        sub_0202b404(*(s32 *)(p + 0x34));
    }
    sub_0202e550(p + 0x3f);
    sub_0204F4A4(*(s16 *)(p + 0x3a));
    func_arm9_020823D8(p);
    sub_020537b4(1);
}
