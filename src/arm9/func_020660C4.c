#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02062338(void);

void func_arm9_020660C4(void)
{
    u8 *p = (u8 *)func_arm9_02062338();
    if (*(s32 *)(p + 0xEC) == 6) {
        *(s32 *)(p + 0xEC) = 0;
    }
}
