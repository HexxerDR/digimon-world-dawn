#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02062370(void);

void func_arm9_020642E8(void)
{
    u8 *p = (u8 *)func_arm9_02062370();
    if (p != 0) {
        *(u16 *)(p + 0x100) = 0;
    }
}
