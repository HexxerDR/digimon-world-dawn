#include "types.h"
#include "ov09_k.h"

void sub_020cc7e0(u16, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
void sub_0204f384(s32);
void sub_0204f99c(u8);

void func_ov09_0228E530(u8 *p)
{
    u32 i;
    if ((*(u16 *)(p + 0x54) & 0x20) == 0) {
        return;
    }
    sub_020cc7e0(0xf, 0);
    sub_020cc7e0(0x10, 0);
    *(u16 *)(p + 0x54) &= ~0x20;
    i = 0;
    do {
        sub_020cc7e0((u16)(i + 7), 0);
        i++;
    } while (i < 8);
    sub_0204fe74(p[0x6b], -1, -1, -1, -1, 0xFFFF);
    sub_0204f384((s8)p[0x5b]);
    sub_0204f99c(p[0x6b]);
}
