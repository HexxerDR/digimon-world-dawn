#include "types.h"
#include "ov00_t.h"
#include "nitro_hwreg.h"

extern void sub_020074a4(s32, s32, s32);
extern void sub_0200144c(void);
extern void sub_02001438(void);
extern void sub_02001410(void);
extern void sub_020013e8(void);
#define REG_BLDCNT_SUB (reg_G2S_DB_BLDCNT)

void func_ov00_022005D0(void)
{
    sub_020074a4(0, 0x6200000, 0x20000);
    sub_020074a4(0, 0x6600000, 0x20000);
    sub_020074a4(0, 0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    REG_BLDCNT_SUB = 0;
}
