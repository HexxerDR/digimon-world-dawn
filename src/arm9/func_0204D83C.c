#include "types.h"
#include "arm9_j.h"

extern u16 data_0214F5C0[];

u16 *func_arm9_0204D83C(s32 i)
{
    return (u16 *)&data_0214F5C0 + i;
}
