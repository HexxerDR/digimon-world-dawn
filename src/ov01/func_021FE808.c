#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0221A950[];

s32 func_ov01_021FE808(s32 add)
{
    s32 cur = *(s16 *)(DAT_0221A950 + 8);
    if (cur + add > *(s16 *)(DAT_0221A950 + 4)) {
        return -1;
    }
    *(s16 *)(DAT_0221A950 + 8) = cur + add;
    return cur;
}
