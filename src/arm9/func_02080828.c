#include "types.h"

extern u8 data_0218EA20[];

void sub_020808b8(u8 *, u16);

static inline u16 PadRead_02080828(void)
{
    return (u16)(((*(volatile u16 *)0x4000130 | *(volatile u16 *)0x27fffa8) ^ 0x2fff) & 0x2fff);
}

static inline s32 PadFold_02080828(void)
{
    return (s32)((*(volatile u16 *)0x27fffa8 & 0x8000) >> 15);
}

void func_arm9_02080828(void)
{
    u16 r4;

    r4 = PadRead_02080828();
    if (PadFold_02080828()) {
        r4 = 0;
    }
    sub_020808b8(data_0218EA20 + 0x30, r4);
    if (*(u32 *)(data_0218EA20 + 4) != 0) {
        return;
    }
    sub_020808b8(data_0218EA20 + 8, (u16)(r4 & ~*(u16 *)data_0218EA20));
}