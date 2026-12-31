#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_020D9B24(void);

u8 *func_arm9_0205B340(void)
{
    u8 *p = func_arm9_020D9B24();
    return p + 4;
}
