/* deque.c (ov03, 0x0224AABC): stacks of pointers that hand out the items of a pool, for the Wi-Fi setup screen (deque.c of Nintendo's DWC utility).
 * Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define IRQ_VBLANK 1

/* 0x0224ABD8 DWCi_QUElForm: one slot more than items; an item in the last one stops the game */
Ov03Stack *DWCi_QUElForm(s32 count)
{
    Ov03Stack *stack = DWCi_HEAPlAlloc((count + 1) * sizeof(void *) + 8, 4);

    stack->capacity = count + 1;
    stack->head = 0;
    stack->tail = 0;
    return stack;
}

/* 0x0224AB98 DWCi_QUElFormEx: filled with the items of an array */
Ov03Stack *DWCi_QUElFormEx(s32 count, void *first, s32 stride)
{
    Ov03Stack *stack = DWCi_QUElForm(count);
    u8 *item = first;
    s32 i;

    for (i = 0; i < count; i++) {
        stack->items[i] = item;
        item += stride;
    }
    stack->tail = count;
    return stack;
}

/* 0x0224AB74 DWCi_QUElDelete */
void DWCi_QUElDelete(Ov03Stack *stack, ...)
{
    DWCi_HEAPlFree_(&stack);
}

/* 0x0224AB14 DWCi_QUElPushBack */
void DWCi_QUElPushBack(Ov03Stack *stack, void *item)
{
    u32 irq = OS_DisableIrqMask(IRQ_VBLANK);
    s32 next = FX_ModS32(stack->tail + 1, stack->capacity);

    if (next == stack->head) {
        OS_Terminate();
    }
    stack->items[stack->tail] = item;
    stack->tail = next;
    OS_EnableIrqMask(irq);
}

/* 0x0224AABC DWCi_QUElPopBack */
void *DWCi_QUElPopBack(Ov03Stack *stack)
{
    void *item = 0;
    u32 irq = OS_DisableIrqMask(IRQ_VBLANK);

    if (stack->head != stack->tail) {
        stack->tail = FX_ModS32(stack->tail + stack->capacity - 1, stack->capacity);
        item = stack->items[stack->tail];
    }
    OS_EnableIrqMask(irq);
    return item;
}
