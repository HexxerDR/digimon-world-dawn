#include "types.h"

extern u32 data_021F6D98;
extern u8 data_021F6DA4[];
extern u8 data_021F6DC8[];
extern u8 data_021F6DB0[];
extern u32 data_021F6DA0;
extern u8 data_021F6F60[];
extern u8 data_021F764C[];
extern u8 data_021F7160[];

void sub_020c66b4(u32);
void sub_020c6ba0(u32, s32);
void sub_020c6b0c(u8 *, u8 *);
void sub_02005c24(u8 *);
void sub_0200ae30(u8 *);
void sub_020c38a4(u8 *);
void sub_020c639c(u8 *, u32);

void func_arm9_020C6790(u32 a, u32 b)
{
    s32 i;
    u8 *q;
    u8 *p;

    if (data_021F6D98 != 0) {
        sub_020c66b4(b);
        return;
    }
    data_021F6D98 = 1;
    sub_020c6ba0((u32)data_021F6DA4, 0);
    q = data_021F6DC8;
    for (i = 0; i < 8; i++) {
        sub_020c6b0c(data_021F6DA4, q);
        q += 0x30;
    }
    sub_02005c24(data_021F6DB0);
    data_021F6DA0 = (u32)data_021F6F60;
    p = data_021F764C;
    for (i = 0; i < 4; i++) {
        *(u32 *)(p + 0x110) &= ~1;
        sub_0200ae30(p + 0x5c);
        sub_020c38a4(p);
        *(u32 *)(p + 0x148) = i;
        *(u8 *)(p + 0x124) = 0;
        *(u32 *)(p + 0x12c) = 0;
        *(u32 *)(p + 0x130) = 0;
        *(u32 *)(p + 0x120) = 0;
        p += 0x170;
    }
    sub_020c66b4(b);
    sub_020c639c(data_021F7160, a);
}
