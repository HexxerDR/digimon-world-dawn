#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_020D9B24(void);

u32 func_arm9_0205B330(void)
{
    u8 *p = func_arm9_020D9B24();
    return *(u32 *)(p + 0x14);
}
