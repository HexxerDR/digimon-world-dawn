#include "types.h"

void sub_020c2a5c(void);
s32 sub_020c46dc(void *, s32);
void sub_020c4300(void *, void *, s32, s32);
s32 sub_020c5538(s32);
void sub_02006fdc(void);
void sub_020c6790(s32, s32);
extern u8 g_arm9_0218EB14[];
extern s32 g_arm9_0218EA78[];
extern u8 g_arm9_0218EA84[];
extern u8 g_arm9_02126F78[];

void func_arm9_02080B0C(void) {
    s32 v;
    sub_020c2a5c();
    v = sub_020c46dc(g_arm9_0218EB14, 0x5f000);
    g_arm9_0218EA78[1] = v;
    sub_020c4300(g_arm9_0218EA84, g_arm9_02126F78, v, 0);
    if (sub_020c5538(g_arm9_0218EA78[1]) == 0) {
        sub_02006fdc();
    }
    sub_020c6790(10, g_arm9_0218EA78[1]);
}
