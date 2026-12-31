/* ov03_0224ba8c: the memory of the Wi-Fi setup screen (heap.c of Nintendo's DWC utility): one heap in the block that the game hands over.
 * Our own C. A mistake of the original in both functions that free: without a block they leave the VBlank interrupt off.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define HEAP_SIZE 0x40000
#define IRQ_VBLANK 1

void sub_020c6dac(s32 heap); /* NNS_FndDestroyExpHeap; the handle is s32 as in arm9_lib.h */

s32 data_02253BA8; /* the heap's handle */

/* 0x0224BBC0 DWCi_HEAPlInit */
void func_ov03_0224BBC0(void *work)
{
    sub_02007528(work, 0, HEAP_SIZE);
    data_02253BA8 = sub_020c6db8(work, HEAP_SIZE, 0);
    if (data_02253BA8 == 0) {
        sub_02006fdc();
    }
}

/* 0x0224BB94 DWCi_HEAPlEnd */
void func_ov03_0224BB94(void)
{
    sub_020c6dac(data_02253BA8);
    data_02253BA8 = 0;
}

/* 0x0224BB48 DWCi_HEAPlAlloc */
void *func_ov03_0224BB48(s32 size, s32 align)
{
    void *block;
    u32 irq = sub_020039bc(IRQ_VBLANK);

    block = sub_020c6d68(data_02253BA8, size, align);
    if (block == 0) {
        sub_02006fdc();
    }
    sub_02003a04(irq);
    return block;
}

/* 0x0224BB24 DWCi_HEAPlAllocEx */
void *func_ov03_0224BB24(s32 size, s32 align)
{
    void *block = func_ov03_0224BB48(size, align);

    sub_02007528(block, 0, size);
    return block;
}

/* 0x0224BAD4 DWCi_HEAPlFree_ */
void func_ov03_0224BAD4(void *pointer)
{
    void **block = pointer;
    u32 irq = sub_020039bc(IRQ_VBLANK);

    if (*block != 0) {
        sub_020c6d28(data_02253BA8, *block);
        sub_02003a04(irq);
        *block = 0;
    }
}

/* 0x0224BA8C DWCi_HEAPlFree2 */
void func_ov03_0224BA8C(void *p)
{
    u32 irq = sub_020039bc(IRQ_VBLANK);

    if (p != 0) {
        sub_020c6d28(data_02253BA8, p);
        sub_02003a04(irq);
    }
}
