#include "types.h"
#include "arm9_cb.h"

s32 func_arm9_020CCE9C(s32 a)
{
    if (a == 0) {
        return -1;
    }
    if (func_arm9_02030C20(a) & 8) {
        return 0x10;
    }
    if (func_arm9_02030C20(a) & 2) {
        return 0xf;
    }
    if (func_arm9_02030C20(a) & 4) {
        return 0xe;
    }
    return -1;
}
