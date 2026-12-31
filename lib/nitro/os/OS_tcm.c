/* OS_tcm of the NitroSDK: address of the data TCM. Assembly by origin (coprocessor access).
 * Public code: pret/pokediamond, arm9/lib/NitroSDK/src/OS_tcm.c. Unchanged. */
#include "OS_tcm.h"
#include "function_target.h"
#include "code32.h"

asm u32 OS_GetDTCMAddress(void) {
    mrc p15, 0x0, r0, c9, c1, 0x0 //Data TCM Base
    ldr r1, =OSi_TCM_REGION_BASE_MASK
    and r0, r0, r1
    bx lr
}
