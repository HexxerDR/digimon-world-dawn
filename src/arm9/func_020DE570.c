#include "types.h"
#include "arm9_ha.h"

extern u8 *g_arm9_021FA888;

u8 *func_arm9_020DE570(s32 i)
{
    if (i < 0 || i > 2) {
        return NULL;
    }
    return g_arm9_021FA888 + 0x4e0 + i * 0x70;
}
