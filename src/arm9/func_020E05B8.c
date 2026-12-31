#include "types.h"

extern u8 *sub_02082320(char *, s32);
extern s32 sub_020824b8(u8 *);
extern char g_arm9_020E05FC[];

void func_arm9_020E05B8(u16 a, u16 b, u16 c)
{
    u8 *o = sub_02082320(g_arm9_020E05FC, 0x10b);
    *(u16 *)(o + 0x20) = a;
    *(u16 *)(o + 0x30) = b;
    *(u16 *)(o + 0x32) = c;
    *(u16 *)(o + 0x1c) = 0;
    *(u16 *)(o + 0x1e) = 0;
    sub_020824b8(o);
}
