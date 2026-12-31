#include "types.h"

/* DWCi_TSKlInit (DWC utility task lists) */

typedef struct {
    u8 pad0[0x10];
    u8 priority;
    u8 pad11[3];
} TaskNode;

typedef struct {
    void *freeTasks;
    void *removals;
    void *list;
    TaskNode head;
    TaskNode tail;
    s32 count;
    u8 active;
    u8 pad39[3];
    void *tasks;
} TaskList;

extern TaskList *data_02253C0C;
extern u8 data_02250284[];

void *sub_0224bb48(s32, s32);
void *sub_0224ab98(s32, void *, s32);
void *sub_0224abd8(s32);
void *sub_0224c46c(void);
void sub_0224c3ac(void *, TaskNode *);
void sub_0224c3bc(void *, TaskNode *);

void func_ov03_0224CE38(void)
{
    s32 i;

    data_02253C0C = sub_0224bb48(sizeof(TaskList) * 2, 4);
    for (i = 0; i < 2; i++) {
        data_02253C0C[i].count = data_02250284[i];
        data_02253C0C[i].tasks = sub_0224bb48(data_02250284[i] * 0x14, 4);
        data_02253C0C[i].freeTasks = sub_0224ab98(data_02250284[i], data_02253C0C[i].tasks, 0x14);
        data_02253C0C[i].removals = sub_0224abd8(data_02250284[i]);
        data_02253C0C[i].list = sub_0224c46c();
        data_02253C0C[i].head.priority = 0;
        data_02253C0C[i].tail.priority = 0xff;
        sub_0224c3ac(data_02253C0C[i].list, &data_02253C0C[i].head);
        sub_0224c3bc(data_02253C0C[i].list, &data_02253C0C[i].tail);
        data_02253C0C[i].active = TRUE;
    }
}
