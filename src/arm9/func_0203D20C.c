#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02082478(void);

s32 func_arm9_0203D20C(void)
{
    s16 *p = (s16 *)func_arm9_02082478();
    return p[0x3c / 2];
}
