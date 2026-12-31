#include "types.h"
#include "ov09_k.h"

extern u8 g_021357C8[];

u32 func_ov09_022855F4(void)
{
    u32 i = 0;
    u8 *p = g_021357C8;
    do {
        if (*(s32 *)(p + i * 0x78 + 0x3000 + 0xa34) == 0) {
            return i;
        }
        i = (i + 1) & 0xff;
    } while (i < 4);
    return 0xff;
}
