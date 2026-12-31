#include "types.h"

extern u8 data_02256AC0[];

void func_ov02_02227E20(s32 a, s32 v)
{
    *(s32 *)(data_02256AC0 + 4) = v;
}
