#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02208468[];

s16 func_ov01_021FB044(s32 a, s32 b)
{
    return *(s16 *)(DAT_02208468 + a * 16 + b * 2);
}
