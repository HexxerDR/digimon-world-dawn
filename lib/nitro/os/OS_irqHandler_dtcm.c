/* NitroSDK OS interrupt handler, the DTCM part (OSi_IrqThreadQueue: the threads that wait for an interrupt), 027E0060-027E0068.
 * Public code: pokediamond, arm9/lib/NitroSDK/src/OS_irqHandler.c. The other parts of the same file stand in OS_irqHandler_itcm.c
 * (OS_IrqHandler, OS_IrqHandler_ThreadSwitch) and OS_irqHandler.c (OS_WaitIrq).
 * No section pragma: this file holds nothing but DTCM data, the build places it. */
#include "OS_thread.h"

OSThreadQueue OSi_IrqThreadQueue = { NULL, NULL };
