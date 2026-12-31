#include "types.h"

extern s32 *data_02253A30;
extern void sub_0222fd60(void);
extern s32 sub_0224a950(s32, s32, s32);
extern void sub_0224a358(s32, s32, s32);
extern void sub_0224a3cc(s32, s32, s32, s32);

void func_ov03_0222FDA0(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 st[2];
    s32 k;
    s32 i;
    st[0] = a2;
    st[1] = a3;
    k = 6;
    sub_0222fd60();
    for (i = 0; i < 4; i++) {
        data_02253A30[i] = sub_0224a950(0, k, 1);
        sub_0224a358(data_02253A30[i], -1, 1);
        k++;
    }
    sub_0224a3cc(data_02253A30[0], -1, a0, st[0]);
    sub_0224a3cc(data_02253A30[1], -1, a1, st[0]);
    sub_0224a3cc(data_02253A30[2], -1, a0, st[1]);
    sub_0224a3cc(data_02253A30[3], -1, a1, st[1]);
}
