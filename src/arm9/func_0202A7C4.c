#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_0202A85C[];
extern void sub_02081110(void);

s32 func_arm9_0202A7C4(s16 a, s16 b, s32 c)
{
    u8 *q;
    s32 i;
    s32 j;
    q = sub_02082320(g_arm9_0202A85C, 0x11b);
    *(u16 *)(q + 0x1c) = 0;
    *(u16 *)(q + 0x1e) = 0;
    *(s16 *)(q + 0x22) = a;
    *(u16 *)(q + 0x24) = 0;
    *(s16 *)(q + 0x26) = -1;
    *(s16 *)(q + 0x28) = b;
    *(u16 *)(q + 0x2a) = 0;
    *(s32 *)(q + 0x4c) = c;
    for (i = 0; i < 0x20; i++) {
        q[0x2c + i] = 0xff;
    }
    for (i = 0; i < 8; i++) {
        ((u16 *)(q + 0x50))[i] = 0;
    }
    *(s32 *)(q + 0x60) = 0;
    sub_02081110();
    return sub_020824b8(q);
}
