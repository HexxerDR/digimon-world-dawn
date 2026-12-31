#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216C178[];

u8 *func_arm9_02053E6C(s32 x)
{
    s32 i;
    u8 *p;
    p = g_arm9_0216C178;
    for (i = 0; i < 3; i++) {
        if (x == *(s32 *)p) {
            return g_arm9_0216C178 + i * 0x164;
        }
        p += 0x164;
    }
    return 0;
}
