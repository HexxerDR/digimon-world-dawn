#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02062338(void);

void func_arm9_020642CC(void)
{
    u8 *p = (u8 *)func_arm9_02062338();
    if (p != 0) {
        *(u16 *)(p + 0x100) = 0;
    }
}
