#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021391FC[];

u8 *func_arm9_020CD158(s32 i)
{
    if (i < 0 || i >= 4) {
        return 0;
    }
    return g_arm9_021391FC + i * 0x78;
}
