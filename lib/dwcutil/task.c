/* task.c (ov03, 0x0224CBE4): the tasks of the Wi-Fi setup screen (task.c of Nintendo's DWC utility): two lists, sorted by priority. List 0 runs in
 * the main loop, list 1 in the VBlank interrupt. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define LISTS 2
#define IRQ_VBLANK 1

struct Ov03Task {
    Ov03Task *prev;
    Ov03Task *next;
    Ov03TaskFunc callback;
    void *arg; /* 0xc */
    u8 priority;
    u8 freeArg;
};

typedef struct {
    Ov03Stack *freeTasks;
    Ov03Stack *removals; /* tasks that go when the list has run */
    Ov03List *list;
    Ov03Task head; /* 0xc: priority 0 and 0xff, the tasks stand between them */
    Ov03Task tail; /* 0x20 */
    s32 count; /* 0x34 */
    u8 active;
    Ov03Task *tasks; /* 0x3c */
} Ov03TaskList;

/* 0x02250284 */
const u8 TSK_NUM[LISTS] = { 128, 32 };

/* 0x02253C0C */
Ov03TaskList *MemTask;

static void deleteTcb(s32 list, Ov03Task *task);
static Ov03Task *formTask(s32 list, Ov03TaskFunc callback, void *arg, u32 priority, u8 freeArg);

/* 0x0224CE38 DWCi_TSKlInit */
void DWCi_TSKlInit(void)
{
    s32 i;

    MemTask = DWCi_HEAPlAlloc(sizeof(Ov03TaskList) * LISTS, 4);
    for (i = 0; i < LISTS; i++) {
        MemTask[i].count = TSK_NUM[i];
        MemTask[i].tasks = DWCi_HEAPlAlloc(TSK_NUM[i] * sizeof(Ov03Task), 4);
        MemTask[i].freeTasks = DWCi_QUElFormEx(TSK_NUM[i], MemTask[i].tasks, sizeof(Ov03Task));
        MemTask[i].removals = DWCi_QUElForm(TSK_NUM[i]);
        MemTask[i].list = DWCi_LSTlForm();
        MemTask[i].head.priority = 0;
        MemTask[i].tail.priority = 0xff;
        DWCi_LSTlPushFront(MemTask[i].list, &MemTask[i].head);
        DWCi_LSTlPushBack(MemTask[i].list, &MemTask[i].tail);
        MemTask[i].active = TRUE;
    }
}

/* 0x0224CDEC DWCi_TSKlEnd */
void DWCi_TSKlEnd(void)
{
    s32 i;

    for (i = 0; i < LISTS; i++) {
        DWCi_LSTlDelete(MemTask[i].list);
        DWCi_QUElDelete(MemTask[i].freeTasks);
    }
    DWCi_HEAPlFree_(&MemTask);
}

/* 0x0224CD24 DWCi_TSKlAct */
void DWCi_TSKlAct(s32 list)
{
    Ov03Task *task;
    s32 i;

    if (MemTask[list].active) {
        for (task = MemTask[list].head.next; task != &MemTask[list].tail; task = task->next) {
            task->callback(task, task->arg);
        }
        for (i = 0; i < MemTask[list].count; i++) {
            task = DWCi_QUElPopBack(MemTask[list].removals);
            if (task == 0) {
                break;
            }
            deleteTcb(list, task);
        }
    }
}

/* 0x0224CD08 DWCi_TSKlForm */
Ov03Task *DWCi_TSKlForm(s32 list, Ov03TaskFunc callback, void *arg, u32 priority)
{
    return formTask(list, callback, arg, priority, FALSE);
}

/* 0x0224CC7C formTask: the new task goes behind those of the same priority */
static Ov03Task *formTask(s32 list, Ov03TaskFunc callback, void *arg, u32 priority, u8 freeArg)
{
    Ov03Task *position;
    Ov03Task *task;
    u32 irq;

    task = DWCi_QUElPopBack(MemTask[list].freeTasks);
    task->callback = callback;
    task->arg = arg;
    task->priority = priority;
    task->freeArg = freeArg;
    irq = OS_DisableIrqMask(IRQ_VBLANK);
    position = MemTask[list].head.next;
    for (;;) {
        if (priority < position->priority) {
            DWCi_LSTlInsert(position, task);
            break;
        }
        position = position->next;
    }
    OS_EnableIrqMask(irq);
    return task;
}

/* 0x0224CC74 DWCi_TSKlChangeFunc */
void DWCi_TSKlChangeFunc(Ov03Task *task, Ov03TaskFunc callback)
{
    task->callback = callback;
}

/* 0x0224CC54 DWCi_TSKlDelete */
void DWCi_TSKlDelete(s32 list, Ov03Task *task)
{
    DWCi_QUElPushBack(MemTask[list].removals, task);
}

/* 0x0224CC48 DWCi_TSKlDeleteEx */
void DWCi_TSKlDeleteEx(s32 list, Ov03Task *task)
{
    deleteTcb(list, task);
}

/* 0x0224CBFC deleteTcb */
static void deleteTcb(s32 list, Ov03Task *task)
{
    if (task->freeArg) {
        DWCi_HEAPlFree_(&task->arg);
    }
    DWCi_LSTlErase(task);
    DWCi_QUElPushBack(MemTask[list].freeTasks, task);
}

/* 0x0224CBE4 DWCi_TSKlOperate: 0 stops a list, 1 lets it run */
void DWCi_TSKlOperate(s32 list, s32 operation)
{
    MemTask[list].active = operation;
}
