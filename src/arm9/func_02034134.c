#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0213AA10[];

u16 func_arm9_02034134(s16 add) {
    u16 *p = (u16 *)g_arm9_0213AA10;
    p[2] = (u16)(p[2] + add);
    if (p[2] > 0x3e7) {
        p[2] = 0x3e7;
    }
    return p[2];
}
