#include "types.h"
#include "nitro_hwreg.h"

extern void sub_020074a4(s32, s32, s32);
extern void sub_020014f8(void);
extern void sub_020014e4(void);
extern void sub_020014c0(void);
extern void sub_0200149c(void);
extern void sub_0204b62c(s32, s32, s32);
extern void sub_02049d94(s32, s32, s32, s32);

void func_arm9_0202DEAC(void) {
    sub_020074a4(0, 0x6000000, 0x80000);
    sub_020074a4(0, 0x6400000, 0x40000);
    sub_020074a4(0, 0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_02049d94(0, 1, 2, 3);
}

