#include "types.h"

extern u8 *data_02253ADC;

void sub_0223b1fc(void);

void func_ov03_0223AFF4(void)
{
    u8 *q;
    s32 i;
    s32 j;
    s32 off;
    s32 v;

    for (i = 0, off = 0; i < 4; i++) {
        q = data_02253ADC + 8 + off;
        for (j = 0; j < 3; j++) {
            v = q[j];
            if (v == 0x30 || v == 0x20 || v == 0) {
                q[j] = (j == 2) ? 0x30 : 0x20;
            } else {
                break;
            }
        }
        off += 3;
    }
    sub_0223b1fc();
}
