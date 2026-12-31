/* Merged source file: arm9 0x020820F0-0x020824C8, 14 functions, with the file's own variables.
 * Written by hand from src/arm9/func_<ADDR>.c; functions and data are in ROM order.
 *   .text 0x020820F0-0x020824C8
 *   .data 0x02129198-0x0212919C   top of the stack of free slots
 *   .bss  0x021EE200-0x021F3400   count, current task, next id, free slots, slots
 * The task list: 80 slots of 256 bytes, a stack of free slots and a list sorted by priority.
 * Edge behind: the wireless manager library starts at 0x020824C8 (evidence). Edge in front: the number helpers share no
 * variable with the tasks, and their seed 0x02129194 and the pointer 0x02129198 here are each loaded by their own address:
 * in one file the pointer would be reached from the seed. */
#include "types.h"
#include "shared/arm9_lib.h"

typedef struct Task {
    void (*run)(void);              /* 0x00 */
    struct Task *prev;              /* 0x04 */
    struct Task *next;              /* 0x08 */
    s32 ended;                      /* 0x0c */
    void (*onEnd)(struct Task *);   /* 0x10 */
    u32 id;                         /* 0x14 */
    u16 priority;                   /* 0x18 */
} Task;

typedef struct {
    Task task;
    u8 work[0x100 - sizeof(Task)];
} TaskSlot;

static u16 sCount_021EE200 = 0;
static u32 sNextId_021EE208 = 0;
static Task *sCurrent_021EE204 = 0;
static Task *sFree_021EE20C[80] = { 0 };
static TaskSlot sSlots_021EE400[80] __attribute__((aligned(0x100))) = { 0 };
static Task **sTop_02129198 = sFree_021EE20C;

void func_arm9_0208221C(void);
void func_arm9_020822C8(void);
void func_arm9_0208231C(void);
Task *func_arm9_0208246C(void);
Task *func_arm9_02082478(u32 id);

/* Empties the task list (DWDS initTasks). */
void func_arm9_020820F0(void)
{
    s32 i;

    for (i = 0; i < 80; i++) {
        sFree_021EE20C[i] = &sSlots_021EE400[i].task;
    }
    sFree_021EE20C[0] = 0;
    sTop_02129198++;
    sSlots_021EE400[0].task.run = func_arm9_0208231C;
    sSlots_021EE400[0].task.priority = 0;
    sSlots_021EE400[0].task.prev = 0;
    sSlots_021EE400[0].task.next = &sSlots_021EE400[1].task;
    sSlots_021EE400[0].task.id = sNextId_021EE208++;
    sFree_021EE20C[1] = 0;
    sTop_02129198++;
    sSlots_021EE400[1].task.run = func_arm9_0208231C;
    sSlots_021EE400[1].task.priority = 0xffff;
    sSlots_021EE400[1].task.prev = &sSlots_021EE400[0].task;
    sSlots_021EE400[1].task.next = 0;
    sSlots_021EE400[1].task.id = sNextId_021EE208++;
    sCurrent_021EE204 = &sSlots_021EE400[0].task;
}

/* runs every task once, then removes the ended ones and counts the rest */
void func_arm9_020821C0(void)
{
    sCurrent_021EE204 = func_arm9_0208246C()->next;
    while (sCurrent_021EE204->next != 0) {
        if (sCurrent_021EE204->ended == 0) {
            sCurrent_021EE204->run();
        }
        sCurrent_021EE204 = sCurrent_021EE204->next;
    }
    func_arm9_0208221C();
    func_arm9_020822C8();
}

/* removes the ended tasks */
void func_arm9_0208221C(void)
{
    Task *next;
    Task *task;
    void (*onEnd)(Task *);

    task = func_arm9_0208246C()->next;
    sCurrent_021EE204 = task;
    if (task->next == 0) {
        return;
    }
    do {
        next = task->next;
        if (task->ended == 1) {
            task->prev->next = next;
            sCurrent_021EE204->next->prev = sCurrent_021EE204->prev;
            if ((onEnd = sCurrent_021EE204->onEnd) != 0) {
                (*onEnd)(sCurrent_021EE204);
            }
            sub_02007528(sCurrent_021EE204, 0, sizeof(TaskSlot));

            *--sTop_02129198 = sCurrent_021EE204;
        }
        sCurrent_021EE204 = next;
        task = next;
    } while (task->next != 0);
}

/* counts the tasks */
void func_arm9_020822C8(void)
{
    sCount_021EE200 = 0;
    sCurrent_021EE204 = func_arm9_0208246C()->next;
    while (sCurrent_021EE204->next != 0) {
        sCount_021EE200++;
        sCurrent_021EE204 = sCurrent_021EE204->next;
    }
}

void func_arm9_0208231C(void)
{
}

/* adds a task behind those of the same priority */
Task *func_arm9_02082320(void (*run)(void), u16 priority)
{
    Task *at;
    Task *task;
    Task **top;

    at = func_arm9_0208246C();
    if (sTop_02129198 == &sFree_021EE20C[80]) {
        sub_02006fdc();
    }
    top = sTop_02129198;
    task = *top;
    *top = 0;
    sTop_02129198++;

    task->run = run;
    task->priority = priority;
    task->id = sNextId_021EE208++;
    if (sNextId_021EE208 == 0) {
        sNextId_021EE208 = 2;
    }

    for (;;) {
        if (at->priority > priority) {
            task->next = at;
            task->prev = at->prev;
            at->prev->next = task;
            at->prev = task;
            return task;
        }
        at = at->next;
    }
}

void func_arm9_020823D8(Task *task)
{
    if (task != 0) {
        task->ended = 1;
    }
}

void func_arm9_020823E8(u32 id)
{
    if (id <= 1) {
        return;
    }
    func_arm9_020823D8(func_arm9_02082478(id));
}

/* ends the tasks whose priority lies in first..last */
void func_arm9_02082400(u32 first, u32 last)
{
    Task *task;

    task = func_arm9_0208246C()->next;
    for (;;) {
        if (task->priority >= first) {
            break;
        }
        task = task->next;
    }
    for (;;) {
        if (task->priority > last) {
            return;
        }
        if (task->next == 0) {
            return;
        }
        task->ended = 1;
        task = task->next;
    }
}

void func_arm9_0208244C(u32 priority)
{
    func_arm9_02082400(priority, priority);
}

Task *func_arm9_0208245C(void)
{
    return sCurrent_021EE204;
}

Task *func_arm9_0208246C(void)
{
    return &sSlots_021EE400[0].task;
}

Task *func_arm9_02082478(u32 id)
{
    Task *task;

    for (task = func_arm9_0208246C()->next; task->next != 0; task = task->next) {
        if (task->id == id) {
            return task;
        }
    }
    return 0;
}

u32 func_arm9_020824B8(Task *task)
{
    if (task != 0) {
        return task->id;
    }
    return 0;
}
