#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214AFF8[];
extern void sub_02203628(void);
extern void sub_0202e1bc(u16, s32, s32);

void func_arm9_02042934(s32 a)
{
    s32 x = func_arm9_02049800(a);
    s32 y = func_arm9_02049800(a);
    s32 z = func_arm9_02049800(a);
    g_arm9_0214AFF8[3] = 0;
    sub_02203628();
    sub_0202e1bc(x, y, z);
}
