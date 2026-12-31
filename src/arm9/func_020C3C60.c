#include "types.h"

extern u32 g_arm9_021F6D58;

s32 sub_0200a8f0(u8 *, u32, s32);
s32 sub_0200a95c(u8 *, s32, s32);

s32 func_arm9_020C3C60(s32 idx, s32 a, s32 n, s32 off)
{
    u8 *obj;
    u32 *s;
    u32 *e;
    u32 len;
    s32 r;

    obj = (u8 *)g_arm9_021F6D58;
    s = *(u32 **)(obj + 0x84);
    if ((u32)idx >= s[2]) {
        return -1;
    }
    e = (u32 *)((u8 *)s + 0xc) + idx * 4;
    len = e[1] - off;
    if (n > len) {
        n = len;
    }
    r = sub_0200a8f0(obj + 0x34, e[0] + off, 0);
    if (r == 0) {
        return -1;
    }
    return sub_0200a95c(obj + 0x34, a, n);
}
