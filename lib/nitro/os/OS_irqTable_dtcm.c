/* NitroSDK OS interrupt table, the DTCM part (OS_IRQTable), 027E0000-027E0058.
 * Public code: pokediamond, arm9/lib/NitroSDK/src/OS_irqTable.c. The arm9 part of the same file (the handlers) stands in
 * arm9_02003834.c.
 * Change: without the lines "#pragma section DTCM begin/end": this file holds nothing but DTCM data, the build places it. */
#include "OS_irqTable.h"

OSIrqFunction OS_IRQTable[22] = {
        OS_IrqDummy,
        OS_IrqDummy,
        OS_IrqDummy,
        OSi_IrqTimer0,
        OSi_IrqTimer1,
        OSi_IrqTimer2,
        OSi_IrqTimer3,
        OS_IrqDummy,
        OSi_IrqDma0,
        OSi_IrqDma1,
        OSi_IrqDma2,
        OSi_IrqDma3,
        OS_IrqDummy,
        OS_IrqDummy,
        OS_IrqDummy,
        OS_IrqDummy,
        OS_IrqDummy,
        OS_IrqDummy,
        OS_IrqDummy,
        OS_IrqDummy,
        OS_IrqDummy,
        OS_IrqDummy
};
