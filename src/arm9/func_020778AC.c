#include "types.h"
#include "arm9_j.h"

u32 func_arm9_020778DC(void);

s32 func_arm9_020778AC(void)
{
    u32 r = func_arm9_020778DC();
    if (r != 0) {
        return *(s16 *)(r + 0x26);
    }
    return 0;
}
