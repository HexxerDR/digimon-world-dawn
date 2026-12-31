#include "types.h"
#include "arm9_j.h"

extern u16 data_02153DE0[];

u16 *func_arm9_0204D82C(s32 i)
{
    return (u16 *)&data_02153DE0 + i;
}
