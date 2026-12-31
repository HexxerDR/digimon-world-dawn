#include "types.h"

extern u8 *data_02253A3C;
extern s32 data_0224F898[];
extern void sub_02230d20(s32, s32, s32);
extern void sub_02230bb8(s32, s32);

void func_ov03_02230C94(s32 a)
{
    s32 i;
    s32 f2;
    s32 f1;

    f2 = 0;
    f1 = 0;
    data_02253A3C[0x11d] = (u8)a;
    for (i = 0; i < 4; i++) {
        sub_02230d20(a, i, ((u16 *)&data_0224F898[i * 12])[1]);
    }
    if (a == 2) {
        f2 = 1;
    } else if (a == 1) {
        f1 = 1;
    }
    sub_02230bb8(0x2f, f2);
    sub_02230bb8(0x30, f1);
}

