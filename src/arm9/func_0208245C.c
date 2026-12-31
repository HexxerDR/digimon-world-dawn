#include "types.h"
#include "arm9_j.h"

extern u8 data_021EE200[];

s32 func_arm9_0208245C(void)
{
    u8 *p = (u8 *)&data_021EE200;
    return *(s32 *)(p + 0x4);
}
