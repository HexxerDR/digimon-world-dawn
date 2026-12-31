/* ov03_0224c2b4: the interrupts of the Wi-Fi setup screen (interrupt.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "ov03_util.h"

extern u8 SDK_AUTOLOAD_DTCM_START[]; /* start of the DTCM, from the linker script */

void func_ov03_0224C2B4(void);

u32 data_02253BCC; /* the game's interrupt mask */
void *data_02253BC8; /* the game's VBlank handler */

/* 0x0224C32C DWCi_ITRlIntr */
void func_ov03_0224C32C(void)
{
    u16 old;

    data_02253BCC = reg_OS_IE;
    sub_02003a3c(0x00040018);
    sub_02003a04(1);
    data_02253BC8 = sub_02003b08(1);
    sub_02003b94(1, func_ov03_0224C2B4);
    sub_02003988(1);
    old = reg_OS_IME;
    reg_OS_IME = 1;
    sub_02006b70();
}

/* 0x0224C2E4 DWCi_ITRlEnd */
void func_ov03_0224C2E4(void)
{
    u16 old = reg_OS_IME;
    reg_OS_IME = 0;
    sub_02003a3c(data_02253BCC);
    sub_02003b94(1, data_02253BC8);
}

/* 0x0224C2B4 intrVBlank */
void func_ov03_0224C2B4(void)
{
    func_ov03_0224CD24(1);
    *(u32 *)((u32)SDK_AUTOLOAD_DTCM_START + 0x3ff8) |= 1; /* OS_SetIrqCheckFlag(OS_IE_V_BLANK) */
}
