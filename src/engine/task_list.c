/* arm9 0x020820F0-0x020824C8, 14 functions, with the file's own variables; functions and data are in ROM order.
 *   .text 0x020820F0-0x020824C8
 *   .data 0x02129198-0x0212919C   top of the stack of free slots
 *   .bss  0x021EE200-0x021F3400   count, current task, next id, free slots, slots
 * The task list: 80 slots of 256 bytes, a stack of free slots and a list sorted by priority. A task is a function that runs
 * once per frame until somebody ends it; it keeps its own variables in the slot behind the Task fields.
 * Where the file begins and ends: behind it, at 0x020824C8, starts the library of the wireless manager. The number helpers in front
 * of it (file_loading.c) share no variable with the tasks, and the ROM loads their seed 0x02129194 and the pointer 0x02129198 each
 * by its own address; in one file the pointer would be reached from the seed. */
#include "types.h"
#include "shared/engine.h"
#include "shared/nitro_sdk.h"

enum {
    MAX_TASKS = 80,                 /* with the two ends of the list */
    TASK_SLOT_SIZE = 0x100,
    LAST_END_ID = 1,                /* 0 and 1 are the ids of the two ends */
    FIRST_TASK_ID = 2,
    LAST_PRIORITY = 0xffff
};

typedef struct Task {
    void (*run)(void);              /* 0x00 */
    struct Task *prev;              /* 0x04 */
    struct Task *next;              /* 0x08 */
    s32 ended;                      /* 0x0c: 1 = is removed at the end of the frame */
    void (*onEnd)(struct Task *);   /* 0x10: called when it is removed, or 0 */
    u32 id;                         /* 0x14: a new number for every task; 0 and 1 are the two ends of the list */
    u16 priority;                   /* 0x18: small numbers run first */
} Task;

typedef struct {
    Task task;
    u8 work[TASK_SLOT_SIZE - sizeof(Task)];     /* 0x1c: the task's own variables, 0 when it starts */
} TaskSlot;

/* 0x021EE200 number of tasks; nothing reads it */
static u16 sTaskCount = 0;
/* 0x021EE208 */
static u32 sNextTaskId = 0;
/* 0x021EE204 the task that runs now */
static Task *sCurrentTask = 0;
/* 0x021EE20C stack of the free slots */
static Task *sFreeTasks[MAX_TASKS] = { 0 };
/* 0x021EE400 */
static TaskSlot sTaskSlots[MAX_TASKS] __attribute__((aligned(0x100))) = { 0 };
/* 0x02129198 where the next free slot stands in sFreeTasks */
static Task **sFreeTasksTop = sFreeTasks;

void Task_RemoveEnded(void);
void Task_CountAll(void);
void Task_DoNothing(void);
Task *Task_GetFirst(void);

/* 0x020820F0 Empties the task list and makes its two ends, which are never removed (DWDS initTasks) */
void Task_InitAll(void)
{
    s32 i;

    for (i = 0; i < MAX_TASKS; i++) {
        sFreeTasks[i] = &sTaskSlots[i].task;
    }

    sFreeTasks[0] = 0;
    sFreeTasksTop++;
    sTaskSlots[0].task.run = Task_DoNothing;
    sTaskSlots[0].task.priority = 0;
    sTaskSlots[0].task.prev = 0;
    sTaskSlots[0].task.next = &sTaskSlots[1].task;
    sTaskSlots[0].task.id = sNextTaskId++;

    sFreeTasks[1] = 0;
    sFreeTasksTop++;
    sTaskSlots[1].task.run = Task_DoNothing;
    sTaskSlots[1].task.priority = LAST_PRIORITY;
    sTaskSlots[1].task.prev = &sTaskSlots[0].task;
    sTaskSlots[1].task.next = 0;
    sTaskSlots[1].task.id = sNextTaskId++;

    sCurrentTask = &sTaskSlots[0].task;
}

/* 0x020821C0 One frame: runs every task once, then removes the ended ones and counts the rest */
void Task_RunAll(void)
{
    for (sCurrentTask = Task_GetFirst()->next; sCurrentTask->next != 0; sCurrentTask = sCurrentTask->next) {
        if (sCurrentTask->ended == 0) {
            sCurrentTask->run();
        }
    }
    Task_RemoveEnded();
    Task_CountAll();
}

/* 0x0208221C Takes the ended tasks out of the list, calls their onEnd and gives their slots back */
void Task_RemoveEnded(void)
{
    Task *next;
    Task *task;
    void (*onEnd)(Task *);

    task = Task_GetFirst()->next;
    sCurrentTask = task;
    while (task->next != 0) {
        next = task->next;
        if (task->ended == 1) {
            task->prev->next = next;
            sCurrentTask->next->prev = sCurrentTask->prev;
            onEnd = sCurrentTask->onEnd;
            if (onEnd != 0) {
                onEnd(sCurrentTask);
            }
            MI_CpuFill8(sCurrentTask, 0, sizeof(TaskSlot));
            sFreeTasksTop--;
            *sFreeTasksTop = sCurrentTask;
        }
        sCurrentTask = next;
        task = next;
    }
}

/* 0x020822C8 Counts the tasks between the two ends of the list */
void Task_CountAll(void)
{
    sTaskCount = 0;
    for (sCurrentTask = Task_GetFirst()->next; sCurrentTask->next != 0; sCurrentTask = sCurrentTask->next) {
        sTaskCount++;
    }
}

/* 0x0208231C The function of the list's two ends */
void Task_DoNothing(void)
{
}

/* 0x02082320 Starts a task: run is called once per frame, behind the tasks of the same priority. The game stops when all
 * 80 slots are taken */
void *Task_Create(void (*run)(void), u16 priority)
{
    Task *at;
    Task *task;
    Task **top;

    at = Task_GetFirst();
    if (sFreeTasksTop == &sFreeTasks[MAX_TASKS]) {
        OS_Terminate();
    }
    top = sFreeTasksTop;
    task = *top;
    *top = 0;
    sFreeTasksTop++;

    task->run = run;
    task->priority = priority;
    task->id = sNextTaskId++;
    if (sNextTaskId == 0) {
        sNextTaskId = FIRST_TASK_ID;
    }

    /* The ROM tests at the top of the loop and jumps back to it; a while would be tested at the bottom */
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

/* 0x020823D8 Ends a task: it does not run any more and is removed at the end of the frame */
void Task_End(void *task)
{
    if (task != 0) {
        ((Task *)task)->ended = 1;
    }
}

/* 0x020823E8 Ends the task with this id, if there still is one */
void Task_EndById(u32 id)
{
    if (id <= LAST_END_ID) {
        return;
    }
    Task_End(Task_GetById(id));
}

/* 0x02082400 Ends all tasks whose priority lies in first..last */
void Task_EndByPriorityRange(u32 first, u32 last)
{
    Task *task;

    task = Task_GetFirst()->next;
    /* The ROM tests at the top of both loops and jumps back to it; a while would be tested at the bottom */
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

/* 0x0208244C Ends all tasks of one priority */
void Task_EndByPriority(u32 priority)
{
    Task_EndByPriorityRange(priority, priority);
}

/* 0x0208245C The task that runs now: this is how a task's function finds its own variables */
void *Task_GetCurrent(void)
{
    return sCurrentTask;
}

/* 0x0208246C The front end of the list */
Task *Task_GetFirst(void)
{
    return &sTaskSlots[0].task;
}

/* 0x02082478 The task with this id, or 0 when it has ended */
void *Task_GetById(u32 id)
{
    Task *task;

    for (task = Task_GetFirst()->next; task->next != 0; task = task->next) {
        if (task->id == id) {
            return task;
        }
    }
    return 0;
}

/* 0x020824B8 The task's id, 0 without a task */
u32 Task_GetId(void *task)
{
    if (task != 0) {
        return ((Task *)task)->id;
    }
    return 0;
}
