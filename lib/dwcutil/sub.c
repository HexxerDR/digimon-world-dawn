/* ov03_0224c914: video memory and power light for the Wi-Fi setup screen (sub.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "ov03_util.h"

/* the game's video memory banks, in the order of 0224CB28 */
s32 data_02253BD8[13];

/* 0x0224CB28 DWCi_ClearVram: takes the banks from the game */
void func_ov03_0224CB28(void)
{
    data_02253BD8[0] = sub_020012f0();
    data_02253BD8[1] = sub_020012dc();
    data_02253BD8[2] = sub_020012b8();
    data_02253BD8[3] = sub_02001294();
    data_02253BD8[4] = sub_02001280();
    data_02253BD8[5] = sub_0200126c();
    data_02253BD8[6] = sub_02001258();
    data_02253BD8[7] = sub_0200121c();
    data_02253BD8[8] = sub_02001208();
    data_02253BD8[9] = sub_020011e0();
    data_02253BD8[10] = sub_020011b8();
    data_02253BD8[11] = sub_02001244();
    data_02253BD8[12] = sub_02001230();
    sub_020017a4(data_02253BD8[11]);
    func_ov03_0224C960();
}

/* 0x0224C9EC DWCi_RepairVram: gives them back */
void func_ov03_0224C9EC(void)
{
    sub_020012f0();
    sub_020012dc();
    sub_0200121c();
    sub_02001208();
    func_ov03_0224C960();
    sub_02001fcc(data_02253BD8[0]);
    sub_02001e60(data_02253BD8[1]);
    sub_02001d4c(data_02253BD8[2]);
    sub_02001c94(data_02253BD8[3]);
    sub_02001a90(data_02253BD8[4]);
    sub_0200199c(data_02253BD8[5]);
    sub_0200185c(data_02253BD8[6]);
    sub_020016d8(data_02253BD8[7]);
    sub_0200165c(data_02253BD8[8]);
    sub_020015d0(data_02253BD8[9]);
    sub_02001544(data_02253BD8[10]);
    sub_02001784(data_02253BD8[12]);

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

/* 0x0224C960 clearVram: all video memory, both sprite tables (sprites off) and palettes */
void func_ov03_0224C960(void)
{
    sub_02001784(0x1f3);
    sub_020074a4(0, (void *)0x6800000, 0x40000);
    sub_020074a4(0, (void *)0x6880000, 0x24000);
    sub_02001230();
    sub_020074a4(0x200, (void *)0x7000000, 0x400);
    sub_020074a4(0, (void *)0x5000000, 0x400);
    sub_020074a4(0x200, (void *)0x7000400, 0x400);
    sub_020074a4(0, (void *)0x5000400, 0x400);
}

/* 0x0224C924 DWCi_SetLedWireless */
void func_ov03_0224C924(void)
{
    u32 v;
    if (sub_0200d46c(&v) != 0) {
        return;
    }
    if (v == 0xf) {
        return;
    }
    sub_0200d4f8(0xf);
}

/* 0x0224C914 DWCi_SetLedNormal */
void func_ov03_0224C914(void)
{
    sub_0200d4f8(1);
}
