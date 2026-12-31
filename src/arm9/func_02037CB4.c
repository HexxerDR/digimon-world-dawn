#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_02037D2C[];
extern s32 g_arm9_0213D900[];
extern void sub_020537a0(s32);

void func_arm9_02037CB4(s8 a, u8 b, u8 c, u16 d)
{
    u8 *p;
    if (func_arm9_020537C8(0xc) != 0) {
        sub_02038444(a);
        return;
    }
    p = sub_02082320(g_arm9_02037D2C, 0x114);
    *(u16 *)(p + 0x1c) = 0;
    *(u16 *)(p + 0x1e) = 0;
    p[0x20] = b;
    p[0x21] = c;
    p[0x22] = a;
    *(u16 *)(p + 0x24) = d;
    g_arm9_0213D900[1] = sub_020824b8(p);
    sub_020537a0(0xc);
}
