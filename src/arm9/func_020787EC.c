#include "types.h"

extern u8 g_arm9_02181C38[];

void func_arm9_020787EC(void)
{
    *(s32 *)(g_arm9_02181C38 + 0x10) = -1;
    *(s32 *)(g_arm9_02181C38 + 4) = 0;
}
