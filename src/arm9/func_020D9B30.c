#include "types.h"
#include "arm9_j.h"

s32 func_arm9_020DC004(void);

s32 func_arm9_020D9B30(void)
{
    s32 r = func_arm9_020DC004();
    return r == 1;
}
