#include "types.h"

extern s32 func_arm9_020537C8(s32);
extern void sub_0202cc4c(s32, s32, s32);
extern char g_arm9_0202C294[];
extern u8 *sub_02082320(char *, s32);
extern s32 sub_020824b8(u8 *);
extern void sub_020537a0(s32);
extern u32 g_02134A40[];

void func_arm9_0202C1EC(s32 a, s32 b, s32 c, s32 d, u16 e) {
    u8 *o;
    if (func_arm9_020537C8(1) != 0) {
        sub_0202cc4c(a, b, e);
        return;
    }
    o = sub_02082320(g_arm9_0202C294, 0x10b);
    *(u16 *)(o + 0x1c) = 0;
    *(u16 *)(o + 0x1e) = 0;
    *(u32 *)(o + 0x20) = 0xffff;
    *(u32 *)(o + 0x24) = 0xffff;
    *(s32 *)(o + 0x4c) = a;
    *(u16 *)(o + 0x2c) = b;
    o[0x3c] = c;
    o[0x3d] = d;
    *(u16 *)(o + 0x28) = e;
    *(s16 *)(o + 0x30) = -1;
    *(u32 *)(o + 0x34) = 0xffff;
    g_02134A40[4] = sub_020824b8(o);
    sub_020537a0(1);
}
