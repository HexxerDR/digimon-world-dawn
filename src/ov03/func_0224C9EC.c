#include "types.h"
#include "nitro_hwreg.h"

/* newer-version name: DWCi_RepairVram */

typedef volatile u16 vu16;
typedef volatile u32 vu32;

extern s32 data_02253BD8;

s32 sub_020012f0(void);
s32 sub_020012dc(void);
s32 sub_0200121c(void);
s32 sub_02001208(void);
void sub_0224c960(void);
void sub_02001fcc(s32);
void sub_02001e60(s32);
void sub_02001d4c(s32);
void sub_02001c94(s32);
void sub_02001a90(s32);
void sub_0200199c(s32);
void sub_0200185c(s32);
void sub_020016d8(s32);
void sub_0200165c(s32);
void sub_020015d0(s32);
void sub_02001544(s32);
void sub_02001784(s32);
s32 sub_0200d5a4(s32);

void func_ov03_0224C9EC(void)
{
    s32 unused;

    sub_020012f0();
    sub_020012dc();
    sub_0200121c();
    sub_02001208();
    sub_0224c960();
    sub_02001fcc(((s32 *)&data_02253BD8)[0]);
    sub_02001e60(((s32 *)&data_02253BD8)[1]);
    sub_02001d4c(((s32 *)&data_02253BD8)[2]);
    sub_02001c94(((s32 *)&data_02253BD8)[3]);
    sub_02001a90(((s32 *)&data_02253BD8)[4]);
    sub_0200199c(((s32 *)&data_02253BD8)[5]);
    sub_0200185c(((s32 *)&data_02253BD8)[6]);
    sub_020016d8(((s32 *)&data_02253BD8)[7]);
    sub_0200165c(((s32 *)&data_02253BD8)[8]);
    sub_020015d0(((s32 *)&data_02253BD8)[9]);
    sub_02001544(((s32 *)&data_02253BD8)[10]);
    sub_02001784(((s32 *)&data_02253BD8)[12]);

    reg_G2_BLDCNT = 0;
    reg_G2S_DB_BLDCNT = 0;
    reg_G2_BG0OFS = 0;
    reg_G2_BG1OFS = 0;
    reg_G2_BG2OFS = 0;
    reg_G2_BG3OFS = 0;
    reg_G2S_DB_BG0OFS = 0;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG3OFS = 0;

    sub_0200d5a4(1);
}
