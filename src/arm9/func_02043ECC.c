#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02049800(void);
void sub_0203e950(u8);

void func_arm9_02043ECC(u8 *p0)
{
    u8 *q = p0 + (u16)func_arm9_02049800();
    sub_0203e950(q[5]);
}
