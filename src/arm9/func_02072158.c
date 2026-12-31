#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217FE7C[];

u8 *func_arm9_02072158(s16 idx) {
    u8 *p = g_arm9_0217FE7C + idx * 0x574;
    if ((p[1] & 1) != 0) {
        return p + 0x468;
    }
    return 0;
}
