#include "types.h"
#include "arm9_j.h"

extern s32 data_02134BE0[];

s32 func_arm9_02033948(void)
{
    s32 *p = (s32 *)&data_02134BE0;
    return p[0xe2c / 4];
}
