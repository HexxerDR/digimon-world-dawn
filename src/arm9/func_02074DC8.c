#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x18];
    u8 *w18;
    u8 pad1c[4];
    s32 w20;
    u8 pad24[4];
    s32 w28;
} G02074DC8;

extern G02074DC8 g_arm9_02180F84;
extern s32 g_arm9_0218EA0C[];

void func_arm9_02074DC8(u16 a, s32 b, s32 c, s16 d)
{
    s32 p;
    u8 *q = g_arm9_02180F84.w18;

    *(u16 *)(q + 0x1c) = 0xff;
    *(u16 *)(q + 0x24) = 0;
    *(u16 *)(q + 0x26) = 0x1e;
    *(s16 *)(q + 0x28) = d;
    p = g_arm9_02180F84.w20;
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        g_arm9_02180F84.w20 = 0;
    }
    p = g_arm9_02180F84.w28;
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        g_arm9_02180F84.w28 = 0;
    }
    sub_020748e4(a);
}

