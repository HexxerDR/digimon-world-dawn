#include "types.h"
#include "arm9_j.h"

extern u8 g_02170F38[];

void func_arm9_02066FA4(s32 p0)
{
    if (*(s16 *)(g_02170F38 + 4) > p0) {
        *(s16 *)(g_02170F38 + 4) = (s16)p0;
    }
}
