#include "types.h"
#include "arm9_cb.h"
#include "nitro_hwreg.h"

void func_arm9_0205D1C0(void)
{
    sub_020074a4(0, 0x06000000, 0x80000);
    sub_020074a4(0, 0x06400000, 0x40000);
    sub_020074a4(0, 0x07000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
    sub_020074a4(0, 0x06200000, 0x20000);
    sub_020074a4(0, 0x06600000, 0x20000);
    sub_020074a4(0, 0x07000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
}

