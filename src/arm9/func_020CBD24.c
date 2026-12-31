#include "types.h"
#include "arm9_cb.h"

extern s32 sub_02082090_r(s32);
extern u8 g_arm9_021357C8[];
extern u8 g_arm9_02135A54[];

u32 func_arm9_020CBD24(void)
{
    u32 i = 0;
    do {
        u32 r = Rand(0x28);
        if (*(s32 *)(g_arm9_021357C8 + r * 0x164 + 0x288) != 0) {
            return *(u32 *)(g_arm9_02135A54 + r * 0x164);
        }
    } while (i++ <= 0xc8);
    return (u16)sub_02082090_r(0x28);
}
