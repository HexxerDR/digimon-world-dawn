#include "types.h"
#include "arm9_cb.h"
#include "nitro_hwreg.h"

void func_arm9_020CA054(void)
{
    sub_0208245c();
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    sub_02049d94(3, 2, 1, 0);
    sub_0204e82c(2, 1);
    sub_0204b6bc(0, 1, 1, 1, 1);
    sub_0204e848(0, 1);
    sub_0204b738(1, 0, 1, 1, 1);
    sub_0204b464();
    sub_0204ef08(2, -1, 0xe);
    sub_0204ef08(0, -1, 0xf);
    sub_0204edbc(2, -1, 0xf);
}
