#include "types.h"
#include "arm9_j.h"

extern u16 data_0214D1C0[];

u16 *func_arm9_0204D81C(s32 i)
{
    return (u16 *)&data_0214D1C0 + i;
}
