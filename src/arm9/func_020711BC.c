#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217F5C0[];

s32 func_arm9_020711BC(u16 idx) {
    u8 *p = g_arm9_0217F5C0 + (s16)idx * 0x3E0;
    if (p[1] & 1) {
        return (s32)(p + 0x340);
    }
    return 0;
}
