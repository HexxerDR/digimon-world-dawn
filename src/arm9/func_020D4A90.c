#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212EB58[];
u8 *func_arm9_020D49C8(void);

u8 *func_arm9_020D4A90(void)
{
    u8 *p = func_arm9_020D49C8();
    s32 v = *(s32 *)(p + 0x38);

    if (v != 0) {
        return (u8 *)(*(s16 *)(p + 0x30) * 0x12 + v + 2);
    }
    return g_arm9_0212EB58;
}
