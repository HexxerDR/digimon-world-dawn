#include "types.h"
extern void func_ov03_02238194(void);
extern void func_ov03_02238218(void);

extern s32 data_02253AC4;
extern u8 data_02253ABC;
extern void sub_0223847c(void);
extern void sub_02238478(void);
extern void sub_0223841c(void);
extern s32 sub_02233850(void);
extern void sub_0224cc48(s32, s32);
extern void sub_02233b00(void *);
extern void sub_02244d2c(void);
extern void sub_02246a40(s32, s32, s32, s32, s32);
extern void sub_02244d90(s32);
extern void sub_0222f7c8(void);

void func_ov03_022384C4(void)
{
    s32 r;

    sub_0223847c();
    sub_02238478();
    sub_0223841c();
    r = sub_02233850();
    if (r == 0) {
        return;
    }
    switch (r) {
    case 1:
        if (data_02253AC4 == 0) {
            return;
        }
        data_02253ABC = 1;
        sub_0224cc48(1, data_02253AC4);
        data_02253AC4 = 0;
        sub_02233b00((void *)func_ov03_02238194);
        break;
    case 2:
        if (data_02253AC4 == 0) {
            return;
        }
        sub_02244d2c();
        sub_02246a40(0xc, 1, 1, -1, 0);
        sub_02244d90(9);
        sub_0222f7c8();
        sub_0224cc48(1, data_02253AC4);
        data_02253AC4 = 0;
        sub_02233b00((void *)func_ov03_02238218);
        break;
    default:
        break;
    }
}
