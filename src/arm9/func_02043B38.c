#include "types.h"
#include "arm9_ca.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_0202EAFC(s16);
extern s32 *sub_02032B4C(s32);
extern void sub_02042ca8(s32, s32);
extern void func_arm9_0202EA00(s32);
extern u8 g_arm9_0214AFF8[];

void func_arm9_02043B38(s32 a)
{
    s32 r5;
    s32 r4;
    u16 temp;

    r5 = func_arm9_02049800(a);
    r4 = func_arm9_02049800(a);
    if (func_arm9_0202EAFC(0xc27) != 0) return;
    temp = *(u16 *)&g_arm9_0214AFF8[0xc];
    if ((temp & 1) != 0) return;
    *(u16 *)&g_arm9_0214AFF8[0xc] = temp | 1;
    sub_02032B4C(r5 + 0xffffd8f0);
    sub_02042ca8(a, r4);
    func_arm9_0202EA00(0xc2a);
}
