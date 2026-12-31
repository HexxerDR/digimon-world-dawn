#include "types.h"
#include "arm9_j.h"

extern u16 data_021585E0[];

u16 *func_arm9_0204D86C(s32 i)
{
    return (u16 *)&data_021585E0 + i;
}
