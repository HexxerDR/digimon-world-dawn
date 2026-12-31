#include "types.h"
#include "ov03_hb.h"

extern s32 sub_0224aecc(s32);
extern void sub_022334a8(void);
extern void sub_02244d90(s32);
extern void sub_02233444(s32);
extern void sub_0223341c(s32);
extern s32 sub_0223b498(s32);
extern void sub_02233430(s32);
extern void sub_02233b00(void *);
extern u8 *data_02253ADC;
extern u8 data_0223B890[];

void func_ov03_0223B8BC(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    sub_022334a8();
    sub_02244d90(0x14);
    if (data_02253ADC[0x14] == 0) {
        sub_02233444(0);
        sub_0223341c(0);
    } else {
        if (sub_0223b498(0x1a) != 0) {
            sub_02233430(0);
        }
        sub_0223341c(0);
    }
    sub_02233b00(data_0223B890);
}
