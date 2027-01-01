/* sub.c (ov03, 0x0224C914): video memory and power light for the Wi-Fi setup screen (sub.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* the game's video memory banks, in the order of 0224CB28 */
/* 0x02253BD8 */
s32 Bank[13];

/* 0x0224CB28 DWCi_ClearVram: takes the banks from the game */
void DWCi_ClearVram(void)
{
    Bank[0] = GX_DisableBankForBG();
    Bank[1] = GX_DisableBankForOBJ();
    Bank[2] = GX_DisableBankForBGExtPltt();
    Bank[3] = GX_DisableBankForOBJExtPltt();
    Bank[4] = GX_DisableBankForTex();
    Bank[5] = GX_DisableBankForTexPltt();
    Bank[6] = GX_DisableBankForClearImage();
    Bank[7] = GX_DisableBankForSubBG();
    Bank[8] = GX_DisableBankForSubOBJ();
    Bank[9] = GX_DisableBankForSubBGExtPltt();
    Bank[10] = GX_DisableBankForSubOBJExtPltt();
    Bank[11] = GX_DisableBankForARM7();
    Bank[12] = GX_DisableBankForLCDC();
    GX_SetBankForARM7(Bank[11]);
    clearVram();
}

/* 0x0224C9EC DWCi_RepairVram: gives them back */
void DWCi_RepairVram(void)
{
    GX_DisableBankForBG();
    GX_DisableBankForOBJ();
    GX_DisableBankForSubBG();
    GX_DisableBankForSubOBJ();
    clearVram();
    GX_SetBankForBG(Bank[0]);
    GX_SetBankForOBJ(Bank[1]);
    GX_SetBankForBGExtPltt(Bank[2]);
    GX_SetBankForOBJExtPltt(Bank[3]);
    GX_SetBankForTex(Bank[4]);
    GX_SetBankForTexPltt(Bank[5]);
    GX_SetBankForClearImage(Bank[6]);
    GX_SetBankForSubBG(Bank[7]);
    GX_SetBankForSubOBJ(Bank[8]);
    GX_SetBankForSubBGExtPltt(Bank[9]);
    GX_SetBankForSubOBJExtPltt(Bank[10]);
    GX_SetBankForLCDC(Bank[12]);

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

    PM_SetLCDPower(1);
}

/* 0x0224C960 clearVram: all video memory, both sprite tables (sprites off) and palettes */
void clearVram(void)
{
    GX_SetBankForLCDC(0x1f3);
    MIi_CpuClearFast(0, (void *)0x6800000, 0x40000);
    MIi_CpuClearFast(0, (void *)0x6880000, 0x24000);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0x200, (void *)0x7000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x5000000, 0x400);
    MIi_CpuClearFast(0x200, (void *)0x7000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x5000400, 0x400);
}

/* 0x0224C924 DWCi_SetLedWireless */
void DWCi_SetLedWireless(void)
{
    u32 v;
    if (PM_GetLEDPattern(&v) != 0) {
        return;
    }
    if (v == 0xf) {
        return;
    }
    PMi_SendLEDPatternCommand(0xf);
}

/* 0x0224C914 DWCi_SetLedNormal */
void DWCi_SetLedNormal(void)
{
    PMi_SendLEDPatternCommand(1);
}
