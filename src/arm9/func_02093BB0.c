#include "types.h"

extern u8 *g_arm9_021F5004;
extern u8 *data_021F4FF8;
extern u8 *data_021F4FFC;
extern u8 *data_021F5000;
extern u8 *data_021F4FF4;

u8 *func_arm9_02093BB0(s32 mask) {
    if (mask & 1) {
        return g_arm9_021F5004;
    }
    if (mask & 2) {
        return data_021F4FF8;
    }
    if (mask & 4) {
        return data_021F4FFC;
    }
    if (mask & 8) {
        return data_021F5000;
    }
    if (mask & 0x10) {
        return data_021F4FF4;
    }
    return 0;
}
