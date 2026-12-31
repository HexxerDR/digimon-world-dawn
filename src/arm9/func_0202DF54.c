#include "types.h"
#include "nitro_hwreg.h"

extern void sub_020074a4(s32, s32, s32);
extern void sub_0200144c(void);
extern void sub_02001438(void);
extern void sub_02001410(void);
extern void sub_020013e8(void);
extern void sub_0204b64c(s32, s32, s32);
extern void sub_02049e24(s32, s32, s32, s32);

void func_arm9_0202DF54(void) {
    sub_020074a4(0, 0x6200000, 0x20000);
    sub_020074a4(0, 0x6600000, 0x20000);
    sub_020074a4(0, 0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    sub_02049e24(0, 1, 2, 3);
}
