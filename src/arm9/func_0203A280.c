#include "types.h"
#include "nitro_hwreg.h"

extern void sub_020074a4(s32, s32, s32);
extern void sub_020014f8(void);
extern void sub_020014e4(void);
extern void sub_020014c0(void);
extern void sub_0200149c(void);
extern void sub_0200144c(void);
extern void sub_02001438(void);
extern void sub_02001410(void);
extern void sub_020013e8(void);

void func_arm9_0203A280(void) {
    sub_020074a4(0, 0x6000000, 0x80000);
    sub_020074a4(0, 0x6400000, 0x40000);
    sub_020074a4(0, 0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
    sub_020074a4(0, 0x6200000, 0x20000);
    sub_020074a4(0, 0x6600000, 0x20000);
    sub_020074a4(0, 0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
}
