/* OS_protectionUnit of the NitroSDK: protection unit on and off. Assembly by origin (coprocessor access).
 * Public code: pret/pokediamond, arm9/lib/NitroSDK/src/OS_protectionUnit.c. Unchanged. */
#include "OS_protectionUnit.h"
#include "code32.h"

asm void OS_EnableProtectionUnit(void)
{
    mrc p15, 0x0, r0, c1, c0, 0x0 //Control Register
    orr r0, r0, #0x1
    mcr p15, 0x0, r0, c1, c0, 0x0 //Control Register
    bx lr
}

asm void OS_DisableProtectionUnit(void)
{
    mrc p15, 0x0, r0, c1, c0, 0x0 //Control Register
    bic r0, r0, #0x1
    mcr p15, 0x0, r0, c1, c0, 0x0 //Control Register
    bx lr
}
