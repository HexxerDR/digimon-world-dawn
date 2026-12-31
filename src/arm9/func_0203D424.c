#include "types.h"
#include "arm9_j.h"

u32 func_arm9_0203D40C(void);
void func_arm9_0203D840(u32, s32);

void func_arm9_0203D424(s32 p0, s32 p1)
{
    u32 r = func_arm9_0203D40C();
    func_arm9_0203D840(r, p1);
}
