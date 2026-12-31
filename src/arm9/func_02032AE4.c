#include "types.h"

extern u8 *g_arm9_02298A54;
extern u8 g_arm9_021357C8[];
extern u8 g_arm9_02135A50[];

u8 *func_arm9_02032AE4(s32 id)
{
    s32 i;
    u8 *p;
    if (id == -2) {
        return g_arm9_02298A54;
    }
    if (id == 0) {
        return 0;
    }
    {
        i = 0;
        p = g_arm9_021357C8;
        do {
            if (id == *(s32 *)(p + 0x288)) {
                return g_arm9_02135A50 + i * 0x164;
            }
            i++;
            p += 0x164;
        } while (i < 0x28);
        return 0;
    }
}
