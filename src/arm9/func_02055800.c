#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02032AE4(void);

u32 func_arm9_02055800(void)
{
    u8 *p = func_arm9_02032AE4();
    return *(u32 *)(p + 0x9C);
}
