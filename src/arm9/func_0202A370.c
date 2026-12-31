#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_02134984[];

s32 func_arm9_0202A370(void)
{
    return g_arm9_02134984[0x38 / 4] == -1;
}
