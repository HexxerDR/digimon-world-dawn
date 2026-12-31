#include "types.h"

void sub_0200ae30(u8 *);
s32 sub_0200aae0(u8 *, s32);
void sub_0200a8f0(u8 *, u32, s32);
s32 sub_0200a95c(u8 *, void *, s32);
void sub_0200aa98(u8 *);

void func_arm9_02080434(s32 a, s32 b, s32 c) {
    u32 t[2];
    u8 buf[0x48];
    sub_0200ae30(buf);
    sub_0200aae0(buf, a);
    sub_0200a8f0(buf, (b << 3) + 4, 0);
    sub_0200a95c(buf, t, 8);
    t[1] &= ~0xc0000000;
    sub_0200a8f0(buf, t[0], 0);
    sub_0200a95c(buf, (void *)c, t[1]);
    sub_0200aa98(buf);
}
