#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021391FC[];
s32 sub_020cd834(s32, s32);

u8 *func_arm9_020CD7FC(s32 a)
{
    s32 i = sub_020cd834(a, (s32)g_arm9_021391FC);

    if (i < 0 || i > 4) {
        return NULL;
    }
    return g_arm9_021391FC + i * 0x78;
}
