#include "types.h"
#include "arm9_ca.h"

extern s32 func_arm9_020537C8(s32);
extern void sub_020537a0(s32);
extern void func_arm9_02038564(void);
extern s32 g_arm9_0213D900[];

void func_arm9_020384F0(u8 a, u8 b, u8 c, u8 d, u16 e)
{
    u8 *p;
    if (func_arm9_020537C8(0xe) != 0) {
        return;
    }
    p = sub_02082320((char *)func_arm9_02038564, 0x114);
    *(u16 *)(p + 0x1c) = 0;
    *(u16 *)(p + 0x1e) = 0;
    p[0x20] = a;
    p[0x21] = b;
    p[0x22] = c;
    p[0x23] = d;
    *(u16 *)(p + 0x24) = e;
    g_arm9_0213D900[4] = sub_020824b8(p);
    sub_020537a0(0xe);
}
