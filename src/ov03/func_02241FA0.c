#include "types.h"

extern u8 data_02253B2C;
extern u8 data_02234840[];
extern u8 data_022420DC[];
extern void sub_02233a88(s32, s32 *);
extern s32 sub_02233a60(void);
extern void sub_02233b00(void *);

void func_ov03_02241FA0(void)
{
    s32 local[1];
    s32 r;
    data_02253B2C = data_02253B2C + 1;
    if (data_02253B2C < 0xb4) {
        return;
    }
    sub_02233a88(0, local);
    r = sub_02233a60();
    if (r != 0 && r == 1 && local[0] != 0) {
        sub_02233b00(data_02234840);
    } else {
        sub_02233b00(data_022420DC);
    }
}
