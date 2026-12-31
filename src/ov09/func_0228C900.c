#include "types.h"
#include "ov09_k.h"

void sub_020cc7e0(u16, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
void sub_0204f384(s32);
void sub_0204f99c(u8);

void func_ov09_0228C900(u8 *p)
{
    u32 i;
    if ((*(u16 *)(p + 0x54) & 0x1000) == 0) {
        return;
    }
    sub_020cc7e0(0x16, 0);
    sub_020cc7e0(0x15, 0);
    i = 0;
    do {
        sub_020cc7e0((u16)(i + 0x17), 0);
        i++;
    } while (i < 6);
    *(u16 *)(p + 0x54) &= ~0x1000;
    sub_0204fe74(p[0x72], -1, -1, -1, -1, 0xFFFF);
    sub_0204f384((s8)p[0x62]);
    sub_0204f99c(p[0x72]);
}
