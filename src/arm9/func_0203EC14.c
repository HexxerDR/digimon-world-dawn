#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_0203E7B4(void);

void func_arm9_0203EC14(s32 a, u16 v)
{
    u8 *p = func_arm9_0203E7B4();
    *(u16 *)(p + 0x22) = v;
}
