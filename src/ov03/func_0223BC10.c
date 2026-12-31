#include "types.h"

extern s32 sub_0224aecc(s32);
extern s32 sub_0222f7f8(void);
extern void sub_0224b1a0(s32);
extern void sub_0222f998(void);
extern void sub_0224b9dc(s32, s32);
extern void sub_02233a88(s32, s32 *);
extern void sub_02233aec(s32, s32);
extern void sub_02233b00(void *);
extern void sub_02233ab0(s32, s32);
extern void sub_0223c338(s32);
extern u8 data_02241258[];
extern u8 data_0223E890[];

void func_ov03_0223BC10(void)
{
    s32 local;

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
    sub_0222f998();
    sub_0224b9dc(1, 1);
    sub_0224b9dc(0, 0x15);
    sub_02233a88(0, &local);
    if (local != 0) {
        sub_02233aec(2, 1);
        sub_02233b00(data_02241258);
        return;
    }
    sub_02233aec(2, 0);
    sub_02233ab0(0, 0);
    sub_0223c338(0);
    sub_02233b00(data_0223E890);
}
