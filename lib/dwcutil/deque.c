/* ov03_0224aabc: stacks of pointers that hand out the items of a pool, for the Wi-Fi setup screen (deque.c of Nintendo's DWC utility).
 * Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define IRQ_VBLANK 1

/* 0x0224ABD8 DWCi_QUElForm: one slot more than items; an item in the last one stops the game */
Ov03Stack *func_ov03_0224ABD8(s32 count)
{
    Ov03Stack *stack = func_ov03_0224BB48((count + 1) * sizeof(void *) + 8, 4);

    stack->capacity = count + 1;
    stack->head = 0;
    stack->tail = 0;
    return stack;
}

/* 0x0224AB98 DWCi_QUElFormEx: filled with the items of an array */
Ov03Stack *func_ov03_0224AB98(s32 count, void *first, s32 stride)
{
    Ov03Stack *stack = func_ov03_0224ABD8(count);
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
void func_ov03_0224AB74(Ov03Stack *stack, ...)
{
    func_ov03_0224BAD4(&stack);
}

/* 0x0224AB14 DWCi_QUElPushBack */
void func_ov03_0224AB14(Ov03Stack *stack, void *item)
{
    u32 irq = sub_020039bc(IRQ_VBLANK);
    s32 next = sub_02000d40(stack->tail + 1, stack->capacity);

    if (next == stack->head) {
        sub_02006fdc();
    }
    stack->items[stack->tail] = item;
    stack->tail = next;
    sub_02003a04(irq);
}

/* 0x0224AABC DWCi_QUElPopBack */
void *func_ov03_0224AABC(Ov03Stack *stack)
{
    void *item = 0;
    u32 irq = sub_020039bc(IRQ_VBLANK);

    if (stack->head != stack->tail) {
        stack->tail = sub_02000d40(stack->tail + stack->capacity - 1, stack->capacity);
        item = stack->items[stack->tail];
    }
    sub_02003a04(irq);
    return item;
}
