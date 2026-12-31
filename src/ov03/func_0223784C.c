#include "types.h"

extern u8 data_02253AB0;
extern u8 data_02253AB4;
extern u8 data_022377F4[];
extern u8 data_022364EC[];
extern u8 data_02236880[];

s32 sub_022344a0(void);
void sub_0224b1a0(s32);
void sub_0224b9dc(s32, s32);
void sub_0222f998(void);
void sub_02233aec(s32, s32);
void sub_02233b00(void *);

void func_ov03_0223784C(void)
{
    if (!(data_02253AB0 == 0 && data_02253AB4 != 0)) {
        if (sub_022344a0() == 0) {
            return;
        }
    }
    sub_0224b1a0(0);
    sub_0224b9dc(0, 0x15);
    if (data_02253AB4 == 0) {
        sub_0222f998();
        sub_0224b9dc(1, 1);
    }
    sub_02233aec(0, 1);
    if (data_02253AB0 != 0) {
        sub_02233b00(data_022377F4);
        return;
    }
    if (data_02253AB4 == 0) {
        sub_0224b9dc(1, 1);
        sub_02233b00(data_022364EC);
    } else {
        sub_02233b00(data_02236880);
    }
}
