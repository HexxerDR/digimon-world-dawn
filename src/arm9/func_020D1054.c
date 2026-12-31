#include "types.h"
#include "arm9_ha.h"

void *sub_0207c2f4(s32);
void *sub_0207c338(s32);

void *func_arm9_020D1054(s32 a, s32 b)
{
    if (a != 0) {
        return sub_0207c2f4(b);
    }
    return sub_0207c338(b);
}
