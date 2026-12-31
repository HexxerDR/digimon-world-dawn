#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020CD5DC(s32 *p)
{
    if (p == NULL || *p == 0) {
        return 0;
    }
    return *(s8 *)((u8 *)p + 0x23);
}
