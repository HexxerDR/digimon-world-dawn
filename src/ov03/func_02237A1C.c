#include "types.h"
extern void func_ov03_022379AC(void);

extern void sub_02237a18(void);
extern void sub_02237a14(void);
extern s32 sub_022469e0(void);
extern void sub_02244d90(s32);
extern void sub_02234488(void *);
extern void sub_022469f4(void);
extern void sub_02233b00(void *);
extern u8 data_02253AB4;

void func_ov03_02237A1C(void)
{
    s32 r;

    sub_02237a18();
    sub_02237a14();
    r = sub_022469e0();
    switch (r) {
    case 0:
        data_02253AB4 = 0;
        sub_02244d90(7);
        break;
    case 1:
        data_02253AB4 = 1;
        sub_02244d90(0xe);
        break;
    default:
        return;
    }
    sub_02234488((void *)0);
    sub_022469f4();
    sub_02233b00((void *)func_ov03_022379AC);
}
