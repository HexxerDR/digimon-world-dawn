#include "types.h"

extern s32 sub_02000d98(s32, s32);
extern void sub_0224b01c(s32, s32);
extern void sub_02239120(s32, s32);
extern void sub_02239094(s32, s32);
extern void sub_0224af54(s32);
extern void sub_02238fd4(void);
extern u16 data_02253AD0;
extern u8 *data_02253AD4;

void func_ov03_02239298(void)
{
    s32 x;
    s32 n;
    s32 k;
    s32 i;

    x = sub_02000d98(data_02253AD0, 0x1c);
    n = data_02253AD4[0x51];
    sub_0224b01c(*(s32 *)(data_02253AD4 + 0xc), 0);
    if (n > 5) {
        n = 5;
    }
    k = x;
    for (i = 0; i < n; i++) {
        sub_02239120(k, i);
        k++;
    }
    k = x;
    for (i = 0; i < n; i++) {
        sub_02239094(k, i);
        k++;
    }
    sub_0224af54(*(s32 *)(data_02253AD4 + 0xc));
    sub_02238fd4();
}
