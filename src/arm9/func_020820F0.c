#include "types.h"

typedef struct Task {
    void (*run)(void);      /* 0x00 */
    struct Task *prev;      /* 0x04 */
    struct Task *next;      /* 0x08 */
    void (*onEnd)(struct Task *); /* 0x0C */
    s32 ended;              /* 0x10 */
    u32 id;                 /* 0x14 */
    u16 priority;           /* 0x18 */
} Task;

/* One slot of the task pool. */
typedef struct {
    Task task;
    u8 work[0x100 - sizeof(Task)];
} TaskSlot;

/* Defined here: the ROM reaches all of them from the one literal 0x021EE200 (docs/RECIPES.md); the pool starts on
   a 0x100 boundary (0x021EE400, the list before it ends at 0x021EE34C). They belong to this function's file. */
u16 data_021EE200 = 0;                /* number of tasks */
u32 data_021EE208 = 0;                /* next task id */
Task *data_021EE204 = 0;              /* current task */
Task *g_arm9_021EE20C[80] = {0};      /* free slots */
__attribute__((aligned(0x100))) TaskSlot data_021EE400[80] = {0};
extern Task **g_arm9_02129198;        /* top of the free slots */

void func_arm9_0208231C(void);

/* Empties the task list (DWDS initTasks). */
void func_arm9_020820F0(void)
{
    s32 i;

    for (i = 0; i < 80; i++) {
        g_arm9_021EE20C[i] = &data_021EE400[i].task;
    }
    g_arm9_021EE20C[0] = 0;
    g_arm9_02129198++;
    data_021EE400[0].task.run = func_arm9_0208231C;
    data_021EE400[0].task.priority = 0;
    data_021EE400[0].task.prev = 0;
    data_021EE400[0].task.next = &data_021EE400[1].task;
    data_021EE400[0].task.id = data_021EE208++;
    g_arm9_021EE20C[1] = 0;
    g_arm9_02129198++;
    data_021EE400[1].task.run = func_arm9_0208231C;
    data_021EE400[1].task.priority = 0xffff;
    data_021EE400[1].task.prev = &data_021EE400[0].task;
    data_021EE400[1].task.next = 0;
    data_021EE400[1].task.id = data_021EE208++;
    data_021EE204 = &data_021EE400[0].task;
}
