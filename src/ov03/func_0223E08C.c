#include "types.h"

// name in pokediamond's asm: ov13_0222D548 (template DWCUtilAddressSettings_ChooseItem, shape 0.77, used as a guide)

s32 sub_0223d54c(void);
void sub_02244d90(s32);
void sub_0223e014(s32);
void sub_0223dfdc(s32);
void sub_0223c57c(void);
s32 sub_0223c3c0(void);
void sub_02246a40(s32, s32, s32, s32, s32);
void sub_02233b00(void *);
s32 sub_0223cd38(s32);
void sub_0223d428(s32, s32, s32);
void sub_0223d00c(void);
void sub_02243a58(void);

extern u8 *data_02253AF4;
extern u8 data_0224FE4C[];
extern u8 data_0223C374[];
extern u8 data_0223DD00[];

void func_ov03_0223E08C(s32 item)
{
    if (sub_0223d54c() == 0) {
        sub_02244d90(9);
        return;
    }

    switch (item) {
    case 2:
    case 3:
        sub_02244d90(6);
        sub_0223e014(((item - 2) ^ 1) != 0);
        return;
    case 7:
    case 8:
        sub_02244d90(6);
        sub_0223dfdc(((item - 7) ^ 1) != 0);
        return;
    }

    data_02253AF4[0x40] = item;
    if (item == 11 || item == 12) {
        sub_0223c57c();
        if (!sub_0223c3c0()) {
            sub_02244d90(9);
            sub_02246a40(6, 1, 1, -1, 0);
            sub_02233b00(data_0223C374);
            return;
        }
        if (item == 11) {
            sub_02244d90(6);
        } else {
            sub_02244d90(0xe);
        }
    } else if (item == 13) {
        sub_0223c57c();
        sub_02244d90(7);
    } else {
        sub_02244d90(6);
        sub_0223d428(0, 1, sub_0223cd38(data_0224FE4C[item]));
        sub_0223d00c();
    }
    sub_02243a58();
    sub_02233b00(data_0223DD00);
}