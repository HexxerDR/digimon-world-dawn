#include "types.h"
#include "ov03_hb.h"

extern s32 sub_0224bb24(s32, s32);
extern s32 sub_0200cf38(void *);
extern void sub_02006fdc(void);
extern void sub_0200cdf0(void *);
extern void sub_0200cbe4(s32, s32, s32, s32);
extern void sub_0200c778(s32);
extern s32 sub_0200c764(s32);
extern void sub_0224c1ec(void);
extern s32 data_02253BB4;

void func_ov03_0224C238(void)
{
    s32 buf[3];
    data_02253BB4 = sub_0224bb24(0x3a, 4);
    if (sub_0200cf38(buf) == 0) {
        sub_02006fdc();
    }
    sub_0200cdf0(buf);
    sub_0200cbe4(0, 4, data_02253BB4, 5);
    sub_0200c778(2);
    if (sub_0200c764(2) != 0) {
        sub_02006fdc();
    }
    sub_0224c1ec();
}
