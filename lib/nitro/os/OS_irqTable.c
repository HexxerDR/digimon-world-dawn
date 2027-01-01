/* NitroSDK OS IRQ callbacks, 02003834-02003954.
 * Public code: pokediamond, arm9/lib/NitroSDK/src/OS_irqTable.c.
 * Change: the DTCM part of the same file, OS_IRQTable, stands in lib/nitro/os/OS_irqTable_dtcm.c. */
#include "sections.h"
#include "OS_irqTable.h"
#include "code32.h"

OSIrqCallbackInfo OSi_IrqCallbackInfo[8] = {
        {NULL, 0, 0},
        {NULL, 0, 0},
        {NULL, 0, 0},
        {NULL, 0, 0},
        {NULL, 0, 0},
        {NULL, 0, 0},
        {NULL, 0, 0},
        {NULL, 0, 0},
};

static u16 OSi_IrqCallbackInfoIndex[8] = {
        8, 9, 10, 11, 3, 4, 5, 6
};

void OS_IrqDummy(void)
{
    //noop
}

void OSi_IrqCallback(s32 index)
{
    OSIrqMask mask = (1UL << OSi_IrqCallbackInfoIndex[index]);
    void (*callback)(void *) = OSi_IrqCallbackInfo[index].func;

    OSi_IrqCallbackInfo[index].func = NULL;

    if (callback)
    {
        (callback)(OSi_IrqCallbackInfo[index].arg);
    }

    OS_SetIrqCheckFlag(mask);

    if (!OSi_IrqCallbackInfo[index].enable)
    {
        (void)OS_DisableIrqMask(mask);
    }
}

void OSi_IrqDma0(void)
{
    OSi_IrqCallback(0);
}

void OSi_IrqDma1(void)
{
    OSi_IrqCallback(1);
}

void OSi_IrqDma2(void)
{
    OSi_IrqCallback(2);
}

void OSi_IrqDma3(void)
{
    OSi_IrqCallback(3);
}

void OSi_IrqTimer0(void)
{
    OSi_IrqCallback(4);
}

void OSi_IrqTimer1(void)
{
    OSi_IrqCallback(5);
}

void OSi_IrqTimer2(void)
{
    OSi_IrqCallback(6);
}

void OSi_IrqTimer3(void)
{
    OSi_IrqCallback(7);
}
