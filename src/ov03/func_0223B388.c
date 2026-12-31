#include "types.h"

extern s32 sub_02233400(void);
extern void sub_02233b00(void *);
extern void sub_02246a40(s32, s32, s32, s32, s32);
extern u8 *data_02253ADC;
extern u8 data_0223B2E0[];
extern u8 data_0223AE58[];
extern u8 data_0223B134[];

void func_ov03_0223B388(void)
{

    if (sub_02233400() != 0) {
        return;
    }
    if (data_02253ADC[0x15] == 0) {
        sub_02233b00(data_0223B2E0);
        return;
    }
    if (data_02253ADC[0x15] == 2) {
        sub_02246a40(6, 3, 1, -1, 0);
        sub_02233b00(data_0223AE58);
        return;
    }
    sub_02246a40(0x47, 2, 1, -1, 0);
    sub_02233b00(data_0223B134);
}
