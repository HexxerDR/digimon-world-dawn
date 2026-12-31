/* ov03_0224cbe4: the tasks of the Wi-Fi setup screen (task.c of Nintendo's DWC utility): two lists, sorted by priority. List 0 runs in
 * the main loop, list 1 in the VBlank interrupt. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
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

const u8 data_02250284[LISTS] = { 128, 32 };

Ov03TaskList *data_02253C0C;

static void func_ov03_0224CBFC(s32 list, Ov03Task *task);
static Ov03Task *func_ov03_0224CC7C(s32 list, Ov03TaskFunc callback, void *arg, u32 priority, u8 freeArg);

/* 0x0224CE38 DWCi_TSKlInit */
void func_ov03_0224CE38(void)
{
    s32 i;

    data_02253C0C = func_ov03_0224BB48(sizeof(Ov03TaskList) * LISTS, 4);
    for (i = 0; i < LISTS; i++) {
        data_02253C0C[i].count = data_02250284[i];
        data_02253C0C[i].tasks = func_ov03_0224BB48(data_02250284[i] * sizeof(Ov03Task), 4);
        data_02253C0C[i].freeTasks = func_ov03_0224AB98(data_02250284[i], data_02253C0C[i].tasks, sizeof(Ov03Task));
        data_02253C0C[i].removals = func_ov03_0224ABD8(data_02250284[i]);
        data_02253C0C[i].list = func_ov03_0224C46C();
        data_02253C0C[i].head.priority = 0;
        data_02253C0C[i].tail.priority = 0xff;
        func_ov03_0224C3AC(data_02253C0C[i].list, &data_02253C0C[i].head);
        func_ov03_0224C3BC(data_02253C0C[i].list, &data_02253C0C[i].tail);
        data_02253C0C[i].active = TRUE;
    }
}

/* 0x0224CDEC DWCi_TSKlEnd */
void func_ov03_0224CDEC(void)
{
    s32 i;

    for (i = 0; i < LISTS; i++) {
        func_ov03_0224C448(data_02253C0C[i].list);
        func_ov03_0224AB74(data_02253C0C[i].freeTasks);
    }
    func_ov03_0224BAD4(&data_02253C0C);
}

/* 0x0224CD24 DWCi_TSKlAct */
void func_ov03_0224CD24(s32 list)
{
    Ov03Task *task;
    s32 i;

    if (data_02253C0C[list].active) {
        for (task = data_02253C0C[list].head.next; task != &data_02253C0C[list].tail; task = task->next) {
            task->callback(task, task->arg);
        }
        for (i = 0; i < data_02253C0C[list].count; i++) {
            task = func_ov03_0224AABC(data_02253C0C[list].removals);
            if (task == 0) {
                break;
            }
            func_ov03_0224CBFC(list, task);
        }
    }
}

/* 0x0224CD08 DWCi_TSKlForm */
Ov03Task *func_ov03_0224CD08(s32 list, Ov03TaskFunc callback, void *arg, u32 priority)
{
    return func_ov03_0224CC7C(list, callback, arg, priority, FALSE);
}

/* 0x0224CC7C formTask: the new task goes behind those of the same priority */
static Ov03Task *func_ov03_0224CC7C(s32 list, Ov03TaskFunc callback, void *arg, u32 priority, u8 freeArg)
{
    Ov03Task *position;
    Ov03Task *task;
    u32 irq;

    task = func_ov03_0224AABC(data_02253C0C[list].freeTasks);
    task->callback = callback;
    task->arg = arg;
    task->priority = priority;
    task->freeArg = freeArg;
    irq = sub_020039bc(IRQ_VBLANK);
    position = data_02253C0C[list].head.next;
    for (;;) {
        if (priority < position->priority) {
            func_ov03_0224C3CC(position, task);
            break;
        }
        position = position->next;
    }
    sub_02003a04(irq);
    return task;
}

/* 0x0224CC74 DWCi_TSKlChangeFunc */
void func_ov03_0224CC74(Ov03Task *task, Ov03TaskFunc callback)
{
    task->callback = callback;
}

/* 0x0224CC54 DWCi_TSKlDelete */
void func_ov03_0224CC54(s32 list, Ov03Task *task)
{
    func_ov03_0224AB14(data_02253C0C[list].removals, task);
}

/* 0x0224CC48 DWCi_TSKlDeleteEx */
void func_ov03_0224CC48(s32 list, Ov03Task *task)
{
    func_ov03_0224CBFC(list, task);
}

/* 0x0224CBFC deleteTcb */
static void func_ov03_0224CBFC(s32 list, Ov03Task *task)
{
    if (task->freeArg) {
        func_ov03_0224BAD4(&task->arg);
    }
    func_ov03_0224C408(task);
    func_ov03_0224AB14(data_02253C0C[list].freeTasks, task);
}

/* 0x0224CBE4 DWCi_TSKlOperate: 0 stops a list, 1 lets it run */
void func_ov03_0224CBE4(s32 list, s32 operation)
{
    data_02253C0C[list].active = operation;
}
