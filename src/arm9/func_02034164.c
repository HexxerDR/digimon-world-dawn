#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0213AA10[];

u16 func_arm9_02034164(s16 add) {
    u16 *p = (u16 *)g_arm9_0213AA10;
    p[3] = (u16)(p[3] + add);
    if (p[3] > 0x3e7) {
        p[3] = 0x3e7;
    }
    return p[3];
}
