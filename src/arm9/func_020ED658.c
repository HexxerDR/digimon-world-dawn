#include "types.h"
#include "arm9_cb.h"

BOOL func_arm9_020ED658(u8 *p)
{
    if ((func_arm9_02030C20(*(s32 *)(p + 0x44)) & 8) != 0) {
        return 1;
    }
    if (*(s32 *)(p + 0x48) == 0) {
        return 0;
    }
    return (func_arm9_02030C20(*(s32 *)(p + 0x48)) & 8) != 0;
}
