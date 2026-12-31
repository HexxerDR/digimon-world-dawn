#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253A88;
extern u8 data_0223517C[];
extern s32 sub_022469e0(void);
extern void sub_02244d90(s32);
extern void sub_022469f4(void);
extern void sub_02233b00(void *);

void func_ov03_022351A8(void)
{
    s32 r = sub_022469e0();
    switch (r) {
    case 1:
        sub_02244d90(0xe);
        data_02253A88 = 1;
        break;
    case 0:
        sub_02244d90(7);
        break;
    default:
        return;
    }
    sub_022469f4();
    sub_02233b00(data_0223517C);
}

