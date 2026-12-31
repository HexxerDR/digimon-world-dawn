#include "types.h"

extern u8 *data_02253ADC;
extern u8 data_0223E890[];
extern u8 data_02250CCC[];
extern u8 data_02003688[];

void sub_0222f998(void);
void sub_0224c4b8(s32);
void sub_0224b1a0(s32);
void sub_0222fcb8(s32, s32);
void sub_0224b9dc(s32, s32);
void sub_02233a88(s32 *, s32);
void sub_02233aec(s32, s32);
void sub_02233ab0(s32, s32);
void sub_02233b00(void *);
void func_0224BAD4(void *);

void func_ov03_0223B2E0(void)
{
    s32 v;

    sub_0222f998();
    sub_0224c4b8(*(s32 *)(data_02253ADC + 4));
    sub_0224b1a0(0);
    sub_0222fcb8((s32)data_02250CCC, (s32)data_02003688);
    sub_0224b9dc(1, 1);
    sub_0224b9dc(0, 0x15);
    sub_02233a88(&v, 0);
    if (v >= 3) {
        v = v + 1;
    }
    sub_02233aec(2, 1);
    sub_02233ab0(0, v + 3);
    sub_02233b00(data_0223E890);
    func_0224BAD4((void *)&data_02253ADC);
}
