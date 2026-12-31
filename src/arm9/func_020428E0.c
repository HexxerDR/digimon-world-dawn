#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214AFF8[];
extern void sub_022035f0(void);
extern void sub_0202e110(u16, s32, s32);

void func_arm9_020428E0(s32 a)
{
    s32 x = func_arm9_02049800(a);
    s32 y = func_arm9_02049800(a);
    s32 z = func_arm9_02049800(a);
    g_arm9_0214AFF8[5] = 0;
    sub_022035f0();
    sub_0202e110(x, y, z);
}
