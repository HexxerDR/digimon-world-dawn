#include "types.h"

extern u32 g_arm9_021F6D58;

void sub_0200748c(s32, s32, s32);

void func_arm9_020C4018(u8 *self, u8 *base)
{
    u32 *s;
    u32 *e;
    u32 t;
    u32 i;
    u32 off;

    sub_0200748c((s32)base, (s32)self, 0x30);
    t = *(u32 *)(self + 0x18);
    *(u32 *)(self + 0x8c) = t == 0 ? 0 : (u32)base + t;
    t = *(u32 *)(self + 0x20);
    *(u32 *)(self + 0x84) = t == 0 ? 0 : (u32)base + t;
    t = *(u32 *)(self + 0x10);
    *(u32 *)(self + 0x88) = t == 0 ? 0 : (u32)base + t;
    s = *(u32 **)(self + 0x84);
    i = 0;
    while (i < s[2]) {
        e = (u32 *)((u8 *)s + 0xc + i * 16);
        t = e[0];
        e[2] = t == 0 ? 0 : (u32)base + t;
        i++;
        s = *(u32 **)(self + 0x84);
    }
    *(u32 *)(self + 0x30) = 0;
    g_arm9_021F6D58 = (u32)self;
}



