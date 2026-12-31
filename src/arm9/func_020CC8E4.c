#include "types.h"
#include "arm9_cb.h"
#include "nitro_hwreg.h"

s32 func_arm9_020CC8E4(s32 a)
{
    if ((s32)(reg_GX_POWCNT & 0x8000) >> 15 == 1) {
        if (a != 0) {
            return 1;
        }
    } else if (a == 0) {
        return 1;
    }
    return 0;
}
