#include "types.h"
#include "arm9_j.h"

s32 func_arm9_0204D7B0(u8 *base) {
    s32 i = 0xF;
    u8 *p = base + 0x168;
    do {
        if (*p == 0) {
            return i;
        }
        p = p - 0x18;
        i = i - 1;
    } while (i >= 0);
    return i;
}
