#include "types.h"

extern u8 data_02253AB8[];
extern u8 data_02237D14[];

s32 sub_0224aecc(s32);
s32 sub_022344a0(void);
void sub_0222f86c(void);
void sub_0224adec(s32, s32, s32, s32);
void sub_02233b00(void *);

void func_ov03_02237E38(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (data_02253AB8[0] == 0) {
        if (sub_022344a0() == 0) {
            return;
        }
    }
    sub_0222f86c();
    if (data_02253AB8[0] == 0) {
        sub_0224adec(3, 1, 1, 8);
    }
    sub_0224adec(3, 0, 0x15, 8);
    sub_02233b00(data_02237D14);
}
