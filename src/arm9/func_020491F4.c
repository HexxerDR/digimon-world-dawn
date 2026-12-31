#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049880(void);
void func_arm9_02049A98(s32 a);
void func_arm9_0203EC50(s32);

void func_arm9_020491F4(s32 p0)
{
    s32 r = func_arm9_02049880();
    func_arm9_02049A98(r);
    func_arm9_0203EC50(p0);
}
