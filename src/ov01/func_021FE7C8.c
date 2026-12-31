#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0221A950[];

s32 func_ov01_021FE7C8(s32 add)
{
    s32 cur = *(s16 *)(DAT_0221A950 + 6);
    if (cur + add > *(s16 *)(DAT_0221A950 + 2)) {
        return -1;
    }
    *(s16 *)(DAT_0221A950 + 6) = cur + add;
    return cur;
}
