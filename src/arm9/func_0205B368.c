#include "types.h"
#include "arm9_j.h"

void func_arm9_020D8DDC(s32, s32, s32);

void func_arm9_0205B368(s32 p0, s32 p1)
{
    func_arm9_020D8DDC(9, 0, p1 + (p0 << 4));
}
