#include "types.h"
#include "ov03_hb.h"

extern void sub_0222fd60(void);
extern s32 sub_0224a950(s32, s32, s32);
extern void sub_0224a358(s32, s32, s32);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern u8 data_0224F81C[];
extern s32 *data_02253A30;

void func_ov03_0222FE8C(s32 a, s32 b, s32 c, s32 d)
{
    s32 j;
    u8 *q;
    sub_0222fd60();
    q = data_0224F81C + a * 2;
    for (j = 0; j < 2; j++) {
        data_02253A30[j] = sub_0224a950(0, *q, 1);
        sub_0224a358(data_02253A30[j], -1, 1);
        q++;
    }
    sub_0224a3cc(data_02253A30[0], -1, b, d);
    sub_0224a3cc(data_02253A30[1], -1, c, d);
}
