#include "types.h"

extern u32 sub_02093B38(void);
s32 sub_020950dc(void);

s32 func_arm9_02093E70(void) {
    u32 r = sub_02093B38();
    if (r <= 1) {
        return 0;
    }
    if (r < 7) {
        return 1;
    }
    if (r == 9) {
        return 4;
    }
    if (r < 10) {
        return 2;
    }
    if (r == 0xb) {
        return 4;
    }
    if (r < 0x10) {
        return 3;
    }
    if (r == 0x10) {
        return 5;
    }
    if (r == 0x11) {
        return 4;
    }
    return sub_020950dc();
}
