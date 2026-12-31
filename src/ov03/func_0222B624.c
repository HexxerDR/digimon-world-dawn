#include "types.h"

void func_ov03_0222B624(s8 *dst, s32 value, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++) {
        *dst++ = (s8)value;
    }
}
