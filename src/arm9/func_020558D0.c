#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02032AE4(void);
void func_arm9_02055860(u32, s32);

void func_arm9_020558D0(s32 p0, s32 p1)
{
    u32 r = func_arm9_02032AE4();
    func_arm9_02055860(r, p1);
}
