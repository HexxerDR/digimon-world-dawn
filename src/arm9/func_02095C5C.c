#include "types.h"

extern u8 data_0211BA28[];
extern u8 data_0211BA30[];

s32 sub_02093bb0(s32);
unsigned long long sub_02006490(void);
void sub_02095684(void *, void *, s32, s32);

void func_arm9_02095C5C(s32 a)
{
    u8 *r4;
    unsigned long long v;
    u32 ip;

    r4 = (u8 *)sub_02093bb0(0x10);
    switch (a) {
    case 3:
        v = sub_02006490();
        *(u32 *)(r4 + 0xcb0) = (u32)v;
        *(u32 *)(r4 + 0xcb4) = (u32)(v >> 32);
        sub_02095684(data_0211BA28, data_0211BA30, (s8)r4[0xd00 + 0x11], 0x200000);
        break;
    case 4:
        v = sub_02006490();
        *(u32 *)(r4 + 0xcb0) = (u32)v;
        *(u32 *)(r4 + 0xcb4) = (u32)(v >> 32);
        ip = r4[0xd0f] * 0xc0;
        sub_02095684(r4 + 0x474 + ip, r4 + 0x47c + ip,
                     *(u16 *)(r4 + 0x400 + ip + 0xa6) - 1, 0x300000);
        break;
    case 5:
        v = sub_02006490();
        *(u32 *)(r4 + 0xcb0) = (u32)v;
        *(u32 *)(r4 + 0xcb4) = (u32)(v >> 32);
        sub_02095684(data_0211BA28, r4 + 0x304 + r4[0xd0f] * 0x24,
                     (s8)r4[0xd00 + 0x11], 0x300000);
        break;
    }
}
