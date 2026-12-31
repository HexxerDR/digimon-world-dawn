#include "types.h"
#include "arm9_j.h"

extern u16 data_021561E0[];

u16 *func_arm9_0204D84C(s32 i)
{
    return (u16 *)&data_021561E0 + i;
}
