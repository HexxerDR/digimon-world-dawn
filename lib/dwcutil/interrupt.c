/* interrupt.c (ov03, 0x0224C2B4): the interrupts of the Wi-Fi setup screen (interrupt.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

extern u8 SDK_AUTOLOAD_DTCM_START[]; /* start of the DTCM, from the linker script */

void intrVBlank(void);

/* 0x02253BCC */
u32 IrqAppli; /* the game's interrupt mask */
/* 0x02253BC8 */
void *FuncAppliVBlank; /* the game's VBlank handler */

/* 0x0224C32C DWCi_ITRlIntr */
void DWCi_ITRlIntr(void)
{
    u16 old;

    IrqAppli = reg_OS_IE;
    OS_SetIrqMask(0x00040018);
    OS_EnableIrqMask(1);
    FuncAppliVBlank = OS_GetIrqFunction(1);
    OS_SetIrqFunction(1, intrVBlank);
    OS_ResetRequestIrqMask(1);
    old = reg_OS_IME;
    reg_OS_IME = 1;
    OS_EnableInterrupts();
}

/* 0x0224C2E4 DWCi_ITRlEnd */
void DWCi_ITRlEnd(void)
{
    u16 old = reg_OS_IME;
    reg_OS_IME = 0;
    OS_SetIrqMask(IrqAppli);
    OS_SetIrqFunction(1, FuncAppliVBlank);
}

/* 0x0224C2B4 intrVBlank */
void intrVBlank(void)
{
    DWCi_TSKlAct(1);
    *(u32 *)((u32)SDK_AUTOLOAD_DTCM_START + 0x3ff8) |= 1; /* OS_SetIrqCheckFlag(OS_IE_V_BLANK) */
}
