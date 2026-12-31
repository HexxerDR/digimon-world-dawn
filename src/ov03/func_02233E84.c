#include "types.h"
#include "ov03_hb.h"
#include "nitro_hwreg.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;

extern s32 data_02253A54;
extern void sub_02000efc(void);
extern s32 sub_020065c8(void);
extern void sub_02006fdc(void);
extern s32 sub_020069fc(void);
extern void sub_02000f44(s32);
extern void sub_02000df0(void);
extern void sub_0200ae60(s32);
extern void sub_0200cfe4(void);
extern void sub_0200e81c(void);
extern void sub_0224cb28(void);
extern void sub_0224bbc0(s32);
extern void sub_0224c32c(void);
extern void sub_0224ce38(void);
extern void sub_0224a170(void);
extern void sub_0224c238(void);
extern void sub_0224af04(void);
extern void *sub_0224bb48(s32, s32);
extern void sub_020a9c38(void);
extern void sub_0224bad4(void *);

void func_ov03_02233E84(void)
{
    s32 local[1];
    s32 ime;

    ime = reg_OS_IME;
    reg_OS_IME = 0;
    sub_02000efc();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    if (sub_020065c8() == 0) {
        sub_02006fdc();
    }
    if (sub_020069fc() == 0) {
        sub_02006fdc();
    }
    sub_02000f44(0);
    sub_02000df0();
    sub_0200ae60(-1);
    sub_0200cfe4();
    sub_0200e81c();
    sub_02000efc();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    sub_0224cb28();
    sub_0224bbc0(data_02253A54);
    sub_0224c32c();
    sub_0224ce38();
    sub_0224a170();
    sub_0224c238();
    sub_0224af04();
    local[0] = (s32)sub_0224bb48(0x700, 0x20);
    sub_020a9c38();
    sub_0224bad4(local);
}
