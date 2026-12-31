#include "types.h"
#include "ov09_k.h"

extern u8 g_021357C8[];

u32 func_ov09_022855B4(void)
{
    u32 n = 0;
    u32 i = 0;
    do {
        if (*(s32 *)(g_021357C8 + i * 0x78 + 0x3000 + 0xa34) != 0) {
            n = (n + 1) & 0xff;
        }
        i = (i + 1) & 0xff;
    } while (i < 4);
    return n;
}
