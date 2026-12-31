#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(s32);
u8 *func_arm9_02062338(u32);
void sub_02062b9c(u8 *, s32);

void func_arm9_02041320(s32 a)
{
    u16 x;
    s32 y;
    u8 *p;
    x = (u16)func_arm9_02049800(a);
    y = func_arm9_02049800(a);
    p = func_arm9_02062338(x);
    if (p == 0) {
        return;
    }
    sub_02062b9c(p, y);
}
