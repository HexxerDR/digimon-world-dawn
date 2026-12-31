#include "types.h"
#include "arm9_j.h"

extern u8 g_02181C38[];

u32 func_arm9_02079F30(void)
{
    return *(s32 *)(g_02181C38 + 4) != 0 ? 0 : *(u32 *)(g_02181C38 + 0xC);
}
