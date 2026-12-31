#include "types.h"

extern u32 sub_02093B38(void);
extern u8 *g_arm9_021F5004;

s32 func_arm9_02093E40(void) {
    s32 r4 = 0xff;
    u32 r = sub_02093B38();
    if (r >= 10 && r <= 16) {
        u8 *p = g_arm9_021F5004;
        r4 = p[0x17];
    }
    return r4;
}
