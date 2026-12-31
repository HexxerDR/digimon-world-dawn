#include "types.h"

typedef struct { s32 a; s32 b; } S2;
extern s32 sub_0200ac04(u8 *, s32);
extern void sub_0200ae30(u8 *);
extern s32 sub_0200ab30(u8 *, S2);
extern s32 sub_020c40e4(u8 *, s32, s32);
extern u32 g_arm9_021F6D58;

void func_arm9_020C4300(u8 *p, s32 unused, s32 a, s32 b)
{
    s32 z = 0;
    *(s32 *)(p + 0x8c) = z;
    *(s32 *)(p + 0x84) = z;
    *(s32 *)(p + 0x88) = z;
    if (sub_0200ac04(p + 0x7c, unused) == 0) {
        return;
    }
    sub_0200ae30(p + 0x34);
    if (sub_0200ab30(p + 0x34, *(S2 *)(p + 0x7c)) == 0) {
        return;
    }
    *(s32 *)(p + 0x30) = 1;
    if (sub_020c40e4(p, a, b) != 0) {
        g_arm9_021F6D58 = (u32)p;
    }
}


