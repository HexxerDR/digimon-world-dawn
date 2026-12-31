#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02032AE4(void);
void func_arm9_02055810(u32, s16);

void func_arm9_02055848(s32 p0, s16 p1)
{
    u32 r = func_arm9_02032AE4();
    func_arm9_02055810(r, p1);
}
