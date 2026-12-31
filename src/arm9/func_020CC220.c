#include "types.h"
#include "arm9_ha.h"

u32 *func_arm9_02032DB8(void);

s32 func_arm9_020CC220(void)
{
    u32 *p;
    p = func_arm9_02032DB8();
    return *p;
}
