#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_0207EB8C(void);

s16 func_arm9_0207EA2C(void)
{
    return *(s16 *)(func_arm9_0207EB8C() + 0x3a);
}
