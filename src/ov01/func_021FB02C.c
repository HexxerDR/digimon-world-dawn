#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02208E78[];

s16 func_ov01_021FB02C(s32 a, s32 b)
{
    return *(s16 *)(DAT_02208E78 + a * 16 + b * 2);
}
