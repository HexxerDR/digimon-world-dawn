#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02032AE4(void);
void func_arm9_02030BB0(u32, s32);

void func_arm9_02030B98(s32 p0, s32 p1)
{
    u32 r = func_arm9_02032AE4();
    func_arm9_02030BB0(r, p1);
}
