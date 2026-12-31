#include "types.h"

s32 func_arm9_02030714(s32 a)
{
    if (a >= 0x41 && a < 0x60) {
        return 0;
    }
    if (a >= 0x61 && a < 0xa7) {
        return 1;
    }
    if (a >= 0xa8 && a < 0x11f) {
        return 2;
    }
    if (a >= 0x120 && a < 0x190) {
        return 3;
    }
    if (a >= 0x191 && a < 0x191 + 100) {
        return 4;
    }
    return 0;
}
