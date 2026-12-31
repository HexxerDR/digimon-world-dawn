#include "types.h"
extern void func_ov03_022364EC(void);
extern void func_ov03_022380E8(void);

extern s32 sub_0224aecc(s32);
extern s32 sub_0222f7f8(void);
extern void sub_0224b1a0(s32);
extern void sub_0222f998(void);
extern void sub_0224b9dc(s32, s32);
extern void sub_02233aec(s32, s32);
extern void sub_02233b00(void *);
extern u8 data_02253AAC;

void func_ov03_02237430(void)
{

    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    if (sub_0222f7f8() == 0) {
        return;
    }
    sub_0224b1a0(0);
    if (data_02253AAC == 0) {
        sub_0222f998();
        sub_0224b9dc(1, 1);
    }
    sub_0224b9dc(0, 0x15);
    if (data_02253AAC == 0) {
        sub_02233aec(0, 1);
        sub_02233b00((void *)func_ov03_022364EC);
    } else {
        sub_02233aec(0, 1);
        sub_02233b00((void *)func_ov03_022380E8);
    }
}
