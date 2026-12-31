#include "types.h"
#include "arm9_j.h"

extern u8 g_02170F38[];

void func_arm9_02066FF4(s32 p0)
{
    if (*(s16 *)(g_02170F38 + 8) > p0) {
        *(s16 *)(g_02170F38 + 8) = (s16)p0;
    }
}
