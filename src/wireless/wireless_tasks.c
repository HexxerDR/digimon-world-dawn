/* arm9 0x020DD26C-0x020DD308, 4 functions, .bss 0x021FA87C-0x021FA884. Compiler 2.0/sp1p5, like the two files behind it.
 * Start of the wireless code: makes the session and the two tasks that keep it running.
 * The data shows that the file ends at 0x020DD308: these 8 bytes stand before the 4 bytes of 0x021FA884, and sizes rise inside one
 * file. */
#include "types.h"
#include "shared/engine.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* Priorities of the two tasks (Task_Create): the first runs early in the frame, the second near its end */
enum {
    WIRELESS_UPDATE_PRIORITY = 0x400,
    WIRELESS_EXCHANGE_PRIORITY = 0xf007
};

/* sWirelessTasks */
enum {
    TASK_UPDATE = 0,
    TASK_EXCHANGE = 1
};

/* ---- types ---- */

/* A task object of task_list.c, as far as this file uses it */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
} Task;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void Wireless_UpdateTask(void);
void Wireless_ExchangeTask(void);
void Wireless_End(void);

/* ---- variables ---- */

/* 0x021FA87C ids of the two tasks, 0 = none */
static u32 sWirelessTasks[2];

/* ---- functions ---- */

/* 0x020DD26C makes the session and its two tasks. NitroMain calls it once. version: see Session_Create */
void Wireless_Start(s32 version)
{
    Task *task;

    Session_Create(version);
    task = Task_Create(Wireless_UpdateTask, WIRELESS_UPDATE_PRIORITY);
    task->onEnd = Wireless_End;
    sWirelessTasks[TASK_UPDATE] = Task_GetId(task);
    task = Task_Create(Wireless_ExchangeTask, WIRELESS_EXCHANGE_PRIORITY);
    sWirelessTasks[TASK_EXCHANGE] = Task_GetId(task);
}

/* 0x020DD2C4 the first task */
void Wireless_UpdateTask(void)
{
    Session_Update();
}

/* 0x020DD2D0 the second task */
void Wireless_ExchangeTask(void)
{
    Session_Exchange();
}

/* 0x020DD2DC end function of the first task: ends the second one */
void Wireless_End(void)
{
    u32 exchangeTask = sWirelessTasks[TASK_EXCHANGE];

    if (exchangeTask != 0) {
        Task_EndById(exchangeTask);
        sWirelessTasks[TASK_EXCHANGE] = 0;
    }
}
