#include "types.h"

extern u8 *data_02253B88;

s16 func_ov03_02248054(u16 x)
{
    s16 i;
    s16 last;
    u16 cnt;
    s16 j;
    u16 rnd;

    last = 0;
    cnt = 0;
    for (i = 0; i < 16; i++) {
        if (x & (1 << i)) {
            last = i + 1;
            cnt++;
        }
    }
    if (cnt <= 1) {
        return last;
    }
    *(u32 *)(data_02253B88 + 0x58) = *(u32 *)(data_02253B88 + 0x58) * 0x10dcd + 0x3039;
    rnd = (cnt * (*(u32 *)(data_02253B88 + 0x58) & 0xff)) >> 8;
    for (j = 0; j < 16; j++) {
        if (x & 1) {
            if (rnd == 0) {
                return j + 1;
            }
            rnd--;
        }
        x >>= 1;
    }
    return 0;
}
