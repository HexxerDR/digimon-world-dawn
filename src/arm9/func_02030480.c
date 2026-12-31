#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02032AE4(void);
void func_arm9_0203D840(u32, s32);

void func_arm9_02030480(s32 p0, u32 p1)
{
    u8 *p = func_arm9_02032AE4();
    func_arm9_0203D840(p1, (s32)(p + 8));
}
