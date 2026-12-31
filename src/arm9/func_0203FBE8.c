#include "types.h"

extern void func_02204968(void);
extern s32 func_arm9_0203E908(s32);
extern void sub_02049774(void *, s32);
extern void sub_0203e8ec(s32, s16);
extern s32 g_arm9_0214B0C8[];
extern s32 g_arm9_0214B148[];

void func_arm9_0203FBE8(void *p)
{
    s32 n;
    s32 *t;
    func_02204968();
    n = func_arm9_0203E908(-0x7ff5);
    if (n == -1) {
        return;
    }
    if (n < 100) {
        t = g_arm9_0214B0C8;
    } else {
        n -= 100;
        t = g_arm9_0214B148;
    }
    if (t[n] != 0) {
        sub_02049774(p, t[n]);
    }
    sub_0203e8ec(-0x7ff5, -0x7ff5 >> 15);
}
