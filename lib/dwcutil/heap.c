/* lib/dwcutil/heap.c (ov03, 0x0224BA8C): the memory of the Wi-Fi setup screen (heap.c of Nintendo's DWC utility): one heap in the block that the game hands over.
 * Our own C. A mistake of the original in both functions that free: without a block they leave the VBlank interrupt off.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define HEAP_SIZE 0x40000
#define IRQ_VBLANK 1

void NNS_FndDestroyExpHeap(s32 heap); /* NNS_FndDestroyExpHeap; the handle is s32 as in nitro_system.h */

/* 0x02253BA8 */
s32 Heap; /* the heap's handle */

/* 0x0224BBC0 DWCi_HEAPlInit */
void DWCi_HEAPlInit(void *work)
{
    MI_CpuFill8(work, 0, HEAP_SIZE);
    Heap = NNS_FndCreateExpHeapEx(work, HEAP_SIZE, 0);
    if (Heap == 0) {
        OS_Terminate();
    }
}

/* 0x0224BB94 DWCi_HEAPlEnd */
void DWCi_HEAPlEnd(void)
{
    NNS_FndDestroyExpHeap(Heap);
    Heap = 0;
}

/* 0x0224BB48 DWCi_HEAPlAlloc */
void *DWCi_HEAPlAlloc(s32 size, s32 align)
{
    void *block;
    u32 irq = OS_DisableIrqMask(IRQ_VBLANK);

    block = NNS_FndAllocFromExpHeapEx(Heap, size, align);
    if (block == 0) {
        OS_Terminate();
    }
    OS_EnableIrqMask(irq);
    return block;
}

/* 0x0224BB24 DWCi_HEAPlAllocEx */
void *DWCi_HEAPlAllocEx(s32 size, s32 align)
{
    void *block = DWCi_HEAPlAlloc(size, align);

    MI_CpuFill8(block, 0, size);
    return block;
}

/* 0x0224BAD4 DWCi_HEAPlFree_ */
void DWCi_HEAPlFree_(void *pointer)
{
    void **block = pointer;
    u32 irq = OS_DisableIrqMask(IRQ_VBLANK);

    if (*block != 0) {
        NNS_FndFreeToExpHeap(Heap, *block);
        OS_EnableIrqMask(irq);
        *block = 0;
    }
}

/* 0x0224BA8C DWCi_HEAPlFree2 */
void DWCi_HEAPlFree2(void *p)
{
    u32 irq = OS_DisableIrqMask(IRQ_VBLANK);

    if (p != 0) {
        NNS_FndFreeToExpHeap(Heap, p);
        OS_EnableIrqMask(irq);
    }
}
