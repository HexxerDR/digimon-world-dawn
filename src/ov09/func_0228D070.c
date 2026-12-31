#include "types.h"
#include "ov09_k.h"

extern u8 g_02291380[];

void sub_02061d5c(u16);
void sub_0207ad14(s32);
void sub_02060524(void);
void sub_020cc7e0(u16, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
void sub_0204f384(s32);
void sub_0204f99c(u8);

void func_ov09_0228D070(u8 *p)
{
    u32 i;
    if ((*(u16 *)(p + 0x54) & 0x10) == 0) {
        return;
    }
    sub_02061d5c(*(u16 *)(g_02291380 + 6));
    sub_02061d5c(*(u16 *)(g_02291380 + 4));
    sub_0207ad14(*(s32 *)(g_02291380 + 0x38));
    sub_0207ad14(*(s32 *)(g_02291380 + 0x44));
    sub_02060524();
    *(u16 *)(p + 0x54) &= ~0x10;
    i = 0;
    do {
        sub_020cc7e0((u16)(i + 7), 0);
        i++;
    } while (i < 8);
    sub_0204fe74(p[0x6a], -1, -1, -1, -1, 0xFFFF);
    sub_0204f384((s8)p[0x5a]);
    sub_0204f99c(p[0x6a]);
}
