#include "types.h"
#include "arm9_ca.h"

extern void sub_020075bc(u8 *, void *, s32);
extern void sub_0204cc5c(s16, s32);

void func_arm9_0204CBC8(s32 a, s32 n, u8 *src, u8 *base)
{
    s32 off;
    s32 sz;
    sz = n * 2;
    off = (u16)(a & 0x3fff);
    sub_020075bc(src, base + off * 2, sz);
    sub_020075bc(src, base + 0x4800 + off * 2, sz);
    if (!(a & 0x4000)) {
        s32 o2 = off & 0xfff0;
        ((u16 *)base)[o2] = 0;
        ((u16 *)(base + 0x4800))[o2] = 0;
    }
    if (a & 0x8000) {
        return;
    }
    sub_0204cc5c(a, (s32)base);
}
