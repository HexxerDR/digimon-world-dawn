#include "types.h"
#include "ov09_k.h"

void sub_0204fe74(u8, s32, s32, s32, s32, u16);
void sub_0204f384(s32);
void sub_0204f99c(u8);

void func_ov09_0228A920(u8 *p)
{
    u16 v = *(u16 *)(p + 0x54);
    if ((v & 0x200) == 0) {
        return;
    }
    *(u16 *)(p + 0x54) = v & ~0x200;
    sub_0204fe74(p[0x6f], -1, -1, -1, -1, 0xFFFF);
    sub_0204f384((s8)p[0x5f]);
    sub_0204f99c(p[0x6f]);
}
