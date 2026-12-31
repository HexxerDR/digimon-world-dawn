#include "types.h"

extern s32 data_0224FD78[];
extern u8 *data_02253AD8;
extern u8 data_0223A6CC[];
extern u8 data_0223A254[];
extern u8 data_0223A4D8[];

s32 sub_02231d0c(void);
void sub_02233b00(void *);
void sub_02246a40(s32, s32, s32, s32, s32);
void sub_02233a88(s32, s32 *);

void func_ov03_0223A7D0(void)
{
    s32 zero;
    s32 arr[2];
    s32 idx;
    s32 flag;

    arr[0] = data_0224FD78[0];
    arr[1] = data_0224FD78[1];
    if (sub_02231d0c() != 0) {
        return;
    }
    flag = data_02253AD8[0x2a];
    if (flag == 0) {
        sub_02233b00(data_0223A6CC);
        return;
    }
    if (flag == 2) {
        sub_02246a40(6, 3, 1, -1, 0);
        sub_02233b00(data_0223A254);
        return;
    }
    sub_02233a88(0, &idx);
    zero = 0;
    sub_02246a40(arr[idx], 2, 1, -1, zero);
    sub_02233b00(data_0223A4D8);
}
