#include "types.h"

extern u8 *data_02253A3C;
extern u8 data_0224F830[];
extern u8 data_0224F834[];
extern void sub_0224a4d8(s32, s32, s32, s32);

void func_ov03_02230BB8(s32 a, s32 b)
{
    u32 *ip;
    u16 h;
    s32 r3;

    if (a < 0) {
        return;
    }
    if (a < 0x2f) {
        ip = *(u32 **)(data_02253A3C + (a << 2) + 0x30);
        *ip = *ip & ~0xc00;
        h = *(u16 *)((u8 *)ip + 4);
        *(u16 *)((u8 *)ip + 4) = (u16)((h & ~0xf000) | (data_0224F830[b] << 12));
        return;
    }
    r3 = a - 0x2f;
    if (r3 < 4) {
        ip = *(u32 **)(data_02253A3C + (r3 << 2) + 0xec);
        *ip = *ip & ~0xc00;
        h = *(u16 *)((u8 *)ip + 4);
        *(u16 *)((u8 *)ip + 4) = (u16)((h & ~0xf000) | (data_0224F830[b] << 12));
        return;
    }
    sub_0224a4d8(*(s32 *)(data_02253A3C + ((a - 0x33) << 2) + 0xfc), -1, 0, data_0224F834[b]);
}
