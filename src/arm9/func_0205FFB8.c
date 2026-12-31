#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02060024(void);

void func_arm9_0205FFB8(void)
{
    u32 r = func_arm9_02060024();
    if (r != 0) {
        *(u8 *)(r + 0x49) = 1;
    }
}
