#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02062370(void);

void func_arm9_02066F54(s32 p0, u16 p1)
{
    u32 r = func_arm9_02062370();
    if (r != 0) {
        *(u16 *)(r + 0x86) = p1;
    }
}
