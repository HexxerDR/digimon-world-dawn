#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0221A950[];

void func_ov01_021FE830(s32 v)
{
    if (*(s16 *)(DAT_0221A950 + 8) > v) {
        *(s16 *)(DAT_0221A950 + 8) = v;
    }
}
