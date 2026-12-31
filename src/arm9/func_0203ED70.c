#include "types.h"

void func_arm9_0203ED70(s32 *p)
{
    s32 i;
    p[6] = p[0x13];
    for (i = 0; i < 3; i++) {
        p[0x13 + i] = p[0x14 + i];
    }
}
