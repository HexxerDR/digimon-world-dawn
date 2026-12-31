#include "types.h"

extern void sub_0224a4d8(s32, s32, s32, s32);
extern u8 *data_02253A40;
extern u8 data_0224FB08[];
extern u8 data_0224FAFC[];

void func_ov03_022325D4(s32 x, s32 y)
{
    u8 *base;
    u32 *ip;
    u16 *h;

    if (x < 0)
    {
        return;
    }
    base = data_02253A40;
    if (x < 10)
    {
        ip = *(u32 **)(data_02253A40 + x * 4 + 0x10);
        *ip = *ip & ~0xc00;
        h = (u16 *)((u8 *)ip + 4);
        *h = (u16)((*h & ~0xf000) | (data_0224FB08[y] << 12));
        return;
    }
    if (x - 10 < 2)
    {
        ip = *(u32 **)(data_02253A40 + (x - 10) * 4 + 0x38);
        *ip = *ip & ~0xc00;
        h = (u16 *)((u8 *)ip + 4);
        *h = (u16)((*h & ~0xf000) | (data_0224FB08[y] << 12));
        return;
    }
    sub_0224a4d8(*(s32 *)(data_02253A40 + (x - 12) * 4 + 0x40), -1, 0, data_0224FAFC[y]);
}

