#include "types.h"

extern u8 data_02250094[];
extern u8 data_02241B5C[];
extern u8 *sub_02244ca8(void);
extern void sub_0200748c(void *, void *, s32);
extern void sub_02233a88(s32, s32 *);
extern s32 sub_02093fe8(void *);
extern void sub_02006fdc(void);
extern void sub_02093dbc(s32, void *);
extern void sub_0224cd08(s32, void *, s32, s32);

void func_ov03_02241DB0(void)
{
    s32 local[1];
    u8 buf[12];
    u8 *r4;
    s32 r;

    r4 = sub_02244ca8();
    sub_0200748c(data_02250094, buf, 0xc);
    sub_02233a88(0, local);
    if (local[0] == 2) {
        buf[10] = 4;
    } else {
        buf[10] = r4[0xf4] + 1;
    }
    r = sub_02093fe8(buf);
    if (r == 0) {
        sub_02006fdc();
    }
    if (local[0] == 0) {
        sub_02093dbc(r4[0xf4], r4);
    }
    sub_0224cd08(0, data_02241B5C, 0, 0x78);
}
