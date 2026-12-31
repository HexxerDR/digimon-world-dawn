#include "types.h"

s32 func_arm9_0204CFA0(s32 a, u8 *b) {
    s32 i;
    if (a == -1) {
        for (i = 0; i < 16; i++) {
            if (b[0] == 1) {
                return 1;
            }
            b += 0x18;
        }
        return 0;
    }
    switch (b[a * 0x18]) {
    case 0:
    case 3:
    case 5:
    case 9:
    case 11:
        return 0;
    default:
        return 1;
    }
}
