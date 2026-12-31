#include "types.h"

extern u8 *data_02253ADC;

void sub_020075bc(void *, void *, s32);
s32 sub_0201fb80(void *);

s32 func_ov03_0223B498(s32 a0)
{
    u8 buf[4];
    u8 *q;
    s32 off;
    s32 i;
    u8 b0;

    off = data_02253ADC[0x14] * 3;
    q = data_02253ADC + 8 + off;
    b0 = q[0];
    if (b0 != 0 && b0 != 0x20) {
        return 1;
    }
    sub_020075bc(q, buf, 3);
    buf[3] = 0;
    for (i = 0; i < 3; i++) {
        if (buf[i] != 0) {
            break;
        }
        buf[i] = 0x20;
    }
    if (sub_0201fb80(buf) >= a0) {
        return 1;
    }
    return 0;
}
