#include "types.h"

extern u8 data_02253B28[];
extern u8 data_02241CA0[];

s32 sub_02093f08(void);
void sub_022301d8(void);
void sub_02244d2c(void);
void sub_02244d90(s32);
void sub_02093e70(void);
void sub_0223bc00(void);
void sub_02233b00(void *);
void sub_0224cc54(s32, s32);

void func_ov03_02241B5C(s32 a)
{
    s32 r;

    r = sub_02093f08();
    if (r == 0) {
        return;
    }
    sub_022301d8();
    sub_02244d2c();
    if (r > 0) {
        data_02253B28[0] = 1;
        sub_02244d90(0x11);
    } else {
        sub_02093e70();
        sub_0223bc00();
        sub_02244d90(0x12);
    }
    sub_02233b00(data_02241CA0);
    sub_0224cc54(0, a);
}
