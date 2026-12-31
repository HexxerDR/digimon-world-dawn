#include "types.h"
#include "arm9_cb.h"
#include "nitro_hwreg.h"

extern void sub_0202eb88(s32);
extern void sub_02049d94(s32, s32, s32, s32);
extern void sub_02049e24(s32, s32, s32, s32);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);

void func_arm9_020E8BE8(s32 *o)
{
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_0204b464();
    func_arm9_0202EA00(0xc4b);
    o[8] = 0;
}
