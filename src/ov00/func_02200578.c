#include "types.h"
#include "ov00_t.h"
#include "nitro_hwreg.h"

extern void sub_020074a4(s32, s32, s32);
extern void sub_020014f8(void);
extern void sub_020014e4(void);
extern void sub_020014c0(void);
extern void sub_0200149c(void);
#define REG_BLDCNT (reg_G2_BLDCNT)

void func_ov00_02200578(void)
{
    sub_020074a4(0, 0x6000000, 0x80000);
    sub_020074a4(0, 0x6400000, 0x40000);
    sub_020074a4(0, 0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    REG_BLDCNT = 0;
}
