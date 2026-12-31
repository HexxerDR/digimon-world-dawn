#include "types.h"
#include "arm9_cb.h"

extern u8 g_arm9_0212D534[];
extern u8 g_arm9_0212D540[];
extern u8 g_arm9_0213D328[];
extern u16 g_arm9_02134BE0_h[];

u8 *func_arm9_020CE888(s32 a)
{
    u8 b2[0x14];
    u8 b1[0x40];
    if (a != g_arm9_02134BE0_h[0]) {
        sub_02004934(b2, g_arm9_0212D534, a / 20);
        sub_0207df58(b1, g_arm9_0212D540, b2);
        sub_0207dcd0(b1, g_arm9_0213D328);
        g_arm9_02134BE0_h[0] = a;
    }
    return g_arm9_0213D328 + (a % 20) * 32;
}
