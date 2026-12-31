#include "types.h"
#include "arm9_cb.h"

extern s16 g_arm9_cb_0212CE80[];

s32 func_arm9_020CCE50(s32 a, s32 b)
{
    if (a < 0 || a >= 6) {
        return 0x11;
    }
    if (b != 0 && (func_arm9_02030C20(b) & 0x10) != 0) {
        return 0x11;
    }
    return g_arm9_cb_0212CE80[a];
}
