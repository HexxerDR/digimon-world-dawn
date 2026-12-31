#include "types.h"
#include "arm9_j.h"

s32 func_arm9_020824B8(u8 *p)
{
    if (p != NULL) {
        return *(s32 *)(p + 0x14);
    }
    return 0;
}
