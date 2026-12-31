#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02058E64(void);

u16 func_arm9_020590BC(void)
{
    u8 *p = func_arm9_02058E64();
    return *(u16 *)(p + 0x2A);
}
