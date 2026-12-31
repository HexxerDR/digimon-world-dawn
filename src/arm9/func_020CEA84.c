#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212DA8C[];

u8 *func_arm9_020CEA84(s32 i)
{
    if (i < 0 || i >= 0x56) {
        return 0;
    }
    return g_arm9_0212DA8C + i * 0x30 + 0x18;
}
