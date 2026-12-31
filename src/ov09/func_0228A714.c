#include "types.h"
#include "ov09_k.h"

void sub_020cc7e0(u16, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
void sub_0204f384(s32);
void sub_0204f99c(u8);

void func_ov09_0228A714(u8 *p, s32 mode)
{
    if ((*(u16 *)(p + 0x54) & 0x100) == 0) {
        return;
    }
    if (mode == 0) {
        sub_020cc7e0(2, 0);
    } else if (mode == 1) {
        sub_020cc7e0(2, 0);
    } else if (mode == 2) {
        sub_020cc7e0(2, 0);
    } else if (mode == 3) {
        sub_020cc7e0(2, 0);
    }
    *(u16 *)(p + 0x54) &= ~0x100;
    sub_0204fe74(p[0x6e], -1, -1, -1, -1, 0xFFFF);
    sub_0204f384((s8)p[0x5e]);
    sub_0204f99c(p[0x6e]);
}
