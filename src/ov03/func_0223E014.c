#include "types.h"

extern u8 *sub_02244ca8(void);
extern void sub_02244c94(s32);
extern void sub_02244c80(s32);
extern void sub_0223d8d0(void);
extern u8 *data_02253AF4;

void func_ov03_0223E014(s32 p)
{
    s32 flag;
    u8 *x;

    x = sub_02244ca8();
    if (x[0xf5] == p) {
        return;
    }
    if (p != 0) {
        if (data_02253AF4[0x43] != 0) {
            flag = 1;
        } else {
            flag = 0;
        }
    } else {
        flag = 0;
        data_02253AF4[0x43] = x[0xf6];
    }
    sub_02244c94(p);
    sub_02244c80(flag);
    sub_0223d8d0();
}
