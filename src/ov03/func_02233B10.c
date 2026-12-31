#include "types.h"
#include "ov03_hb.h"
#include "nitro_hwreg.h"

extern void sub_02000efc(void);
extern void sub_0224c914(void);
extern void sub_0224c204(void);
extern void sub_0224c2e4(void);
extern void sub_02244db4(void);
extern void sub_0224a82c(void);
extern void sub_0224c548(void);
extern void sub_0224b5c4(void);
extern void sub_0224aef0(void);
extern void sub_0224a0e4(void);
extern void sub_0224cdec(void);
extern void sub_0224bb94(void);
extern void sub_0224c9ec(void);

void func_ov03_02233B10(void)
{
    sub_02000efc();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    sub_0224c914();
    sub_0224c204();
    sub_0224c2e4();
    sub_02244db4();
    sub_0224a82c();
    sub_0224c548();
    sub_0224b5c4();
    sub_0224aef0();
    sub_0224a0e4();
    sub_0224cdec();
    sub_0224bb94();
    sub_0224c9ec();
}
