#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253B28[];
extern u8 data_02241D3C[];
extern void sub_02241e48(void);
extern void sub_02233a88(s32, s32 *);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_0222fc68(s32);
extern void sub_0222fff0(void);
extern void sub_0222fbb4(s32);
extern void sub_0222f1d8(s32);
extern void sub_02241db0(void);
extern void sub_02230224(s32);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);

void func_ov03_02241F0C(void)
{
    s32 local[1];
    data_02253B28[0] = 0;
    sub_02241e48();
    sub_02233a88(0, local);
    if (local[0] == 0) {
        sub_0222f9dc(0x31, -1, 0);
    }
    sub_0222fc68(2);
    if (local[0] == 0) {
        sub_0222fff0();
    }
    sub_0222fbb4(0x2c);
    sub_0222f1d8(0);
    sub_02241db0();
    sub_02230224(0);
    sub_02244d90(0xc);
    sub_02233b00(data_02241D3C);
}
