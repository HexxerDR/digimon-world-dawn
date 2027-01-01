/* NitroSDK OS cache control, 02005C40-02005D3C.
 * Public code: pokediamond, arm9/lib/NitroSDK/src/OS_cache.c, unchanged but for the names of the labels (n31). */
#include "OS_cache.h"
#include "nitro/types.h"
#include "code32.h"

asm void DC_InvalidateAll(void)
{
    mov r0, #0
    mcr p15, 0, r0, c7, c6, 0 //Invalidate Entire Data Cache
    bx lr
}

asm void DC_StoreAll(void)
{
    mov r1, #0

storeNextSet:
    mov r0, #0

storeNextIndex:
    orr r2, r1, r0
    mcr p15, 0, r2, c7, c10, 2 //Clean Data Cache Line Set/Index
    add r0, r0, #32
    cmp r0, #0x400
    blt storeNextIndex

    add r1, r1, #0x40000000
    cmp r1, #0
    bne storeNextSet

    bx lr
}

asm void DC_FlushAll(void)
{
    mov r12, #0
    mov r1, #0

flushNextSet:
    mov r0, #0

flushNextIndex:
    orr r2, r1, r0
    mcr p15, 0, r12, c7, c10, 4 //Drain Write Buffer
    mcr p15, 0, r2, c7, c14, 2 //Clean and Invalidate Data Cache Line Set/Index
    add r0, r0, #32
    cmp r0, #0x400
    blt flushNextIndex

    add r1, r1, #0x40000000
    cmp r1, #0
    bne flushNextSet

    bx lr
}

asm void DC_InvalidateRange(register void *startAddr, register u32 nBytes)
{
    add r1, r1, r0
    bic r0, r0, #31

invalidateNextLine:
    mcr p15, 0, r0, c7, c6, 1 //Invalidated Data Cache Line Virtual Address
    add r0, r0, #32
    cmp r0, r1
    blt invalidateNextLine

    bx lr
}

asm void DC_StoreRange(register void *startAddr, register u32 nBytes)
{
    add r1, r1, r0
    bic r0, r0, #31

storeNextLine:
    mcr p15, 0, r0, c7, c10, 1 //Clean Data Cache Line Virtual Address
    add r0, r0, #32
    cmp r0, r1
    blt storeNextLine

    bx lr
}

asm void DC_FlushRange(register const void *startAddr, register u32 nBytes)
{
    mov r12, #0
    add r1, r1, r0
    bic r0, r0, #31

flushNextLine:
    mcr p15, 0, r12, c7, c10, 4 //Drain Write Buffer
    mcr p15, 0, r0, c7, c14, 1 //Clean and Invalidate Data Cache Line Virtual Address
    add r0, r0, #32
    cmp r0, r1
    blt flushNextLine

    bx lr
}

asm void DC_WaitWriteBufferEmpty(void)
{
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4 //Drain Write Buffer
    bx lr
}

asm void IC_InvalidateAll(void)
{
    mov r0, #0
    mcr p15, 0, r0, c7, c5, 0 //Invalidate Entire Instruction Cache
    bx lr
}

asm void IC_InvalidateRange(register void *startAddr, register u32 nBytes)
{
    add r1, r1, r0
    bic r0, r0, #31

invalidateNextCodeLine:
    mcr p15, 0, r0, c7, c5, 1 //Invalidate Instruction Cache Line Virtual Address
    add r0, r0, #32
    cmp r0, r1
    blt invalidateNextCodeLine

    bx lr
}
