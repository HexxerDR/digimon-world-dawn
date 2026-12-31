#include "types.h"
#include "arm9_j.h"

extern s32 data_02138BE0[];

s32 func_arm9_02033908(void)
{
    s32 *p = (s32 *)&data_02138BE0;
    return p[0x614 / 4];
}
