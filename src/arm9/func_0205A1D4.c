#include "types.h"

extern u8 sub_0205a3f8(s32);
extern void sub_02059024(s32, u8);
extern u8 g_arm9_0216FD60[];

void func_arm9_0205A1D4(s32 a, u16 v)
{
    u8 *p;
    s32 off;
    p = g_arm9_0216FD60 + (off = sub_0205a3f8(a) * 0x220);
    sub_02059024(p[5], v);
    *(u16 *)(p + 0x98) = v;
    *(u16 *)(p + 0x13c) = v;
    sub_02059024(p[6], v);
    sub_02059024(p[7], v);
    *(u16 *)(p + 0x82) = v;
    g_arm9_0216FD60[off] |= 0x20;
}
