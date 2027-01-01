/* ov06 0x02296218-0x02296514, 6 functions, variable at 0x02298B64.
 * FarmBrowser_: look through all farms. The sub screen shows FarmInfo_ (farm_info.c) with arrows to the other farms, the main screen
 * FarmStats_ (farm_stats.c) with the page that is chosen there. The farm page of the main menu opens it (main_menu_farm.c). */
#include "types.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/save_block.h"
#include "shared/sound.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* FarmBrowserTask.state */
enum {
    BROWSER_START = 0,
    BROWSER_OPEN_STATS = 5,
    BROWSER_LOOK = 10,
    BROWSER_CLOSE_STATS = 20,
    BROWSER_CLOSE_INFO = 30,
    BROWSER_CLOSING = 40
};

enum {
    TASK_PRIORITY = 0x110
};

/* ---- types ---- */

/* The task */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 state;                          /* 0x1c: BROWSER_START... */
    s32 farm;                           /* 0x20: number of the farm */
    s32 farmCount;                      /* 0x24 */
} FarmBrowserTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

FarmBrowserTask *FarmBrowser_GetTask(void);
void FarmBrowser_Init(FarmBrowserTask *task);

/* ---- variable ---- */

/* 0x02298B64 0 = not open */
s32 sFarmBrowserTaskId;

/* ---- functions ---- */

/* 0x02296218 the task, 0 if there is none */
FarmBrowserTask *FarmBrowser_GetTask(void)
{
    if (sFarmBrowserTaskId == 0) {
        return 0;
    }
    return Task_GetById(sFarmBrowserTaskId);
}

/* 0x0229623C starts with the first farm */
void FarmBrowser_Open(void)
{
    FarmBrowserTask *task = Task_Create((void (*)(void))FarmBrowser_Task, TASK_PRIORITY);

    task->onEnd = FarmBrowser_End;
    task->state = BROWSER_START;
    task->farm = 0;
    task->farmCount = Farm_Count();
    FarmBrowser_Init(task);
    sFarmBrowserTaskId = Task_GetId(task);
}

/* 0x02296294 1 when it is closed */
s32 FarmBrowser_IsClosed(void)
{
    return sFarmBrowserTaskId == 0;
}

/* 0x022962B0 */
void FarmBrowser_Init(FarmBrowserTask *task)
{
    task->state = BROWSER_START;
    Window_SetLayersSub(0, 1);
}

/* 0x022962CC runs when the task ends */
void FarmBrowser_End(void)
{
    Task_GetCurrent();
    sFarmBrowserTaskId = 0;
}

/* 0x022962E8 opens the two panels, goes to the previous or next farm, shows the chosen page, closes both. unread: nobody reads it */
void FarmBrowser_Task(void *unread)
{
    FarmBrowserTask *task;
    s32 state;
    s32 changed;                        /* another farm; also the page FARM_PAGE_... */
    s32 input;

    task = FarmBrowser_GetTask();
    state = task->state;
    changed = 0;
    switch (state) {
    case BROWSER_START:
        FarmInfo_Open(FARM_INFO_BACK | FARM_INFO_OTHER_FARMS | FARM_INFO_TABS, 3);
        FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        task->state = BROWSER_OPEN_STATS;
        return;
    case BROWSER_OPEN_STATS:
        FarmStats_Open(FARM_STATS_MAIN, 1, 0);
        FarmStats_Set(changed, Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        task->state = BROWSER_LOOK;
        return;
    case BROWSER_LOOK:
        input = FarmInfo_GetInput();
        if (input == FARM_INFO_PREVIOUS_FARM) {
            if (task->farmCount > 1) {
                task->farm = (task->farm + task->farmCount - 1) % task->farmCount;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            changed = 1;
            FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
            FarmInfo_SetPage(task->farm + 1, task->farmCount);
        } else if (input == FARM_INFO_NEXT_FARM) {
            if (task->farmCount > 1) {
                task->farm = (task->farm + task->farmCount + 1) % task->farmCount;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
            FarmInfo_SetPage(task->farm + 1, task->farmCount);
            changed = 1;
        } else if (input == FARM_INFO_CANCELLED) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->state = BROWSER_CLOSE_STATS;
        }
        if (Input_IsHeld(INPUT_PEN | INPUT_DIRECTIONS) != 0 && changed == 0) {
            return;
        }
        changed = FarmInfo_GetTab();
        FarmStats_Set(changed, Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        return;
    case BROWSER_CLOSE_STATS:
        FarmStats_Close(1, changed);
        task->state = BROWSER_CLOSE_INFO;
        return;
    case BROWSER_CLOSE_INFO:
        FarmInfo_Close();
        task->state = BROWSER_CLOSING;
        return;
    case BROWSER_CLOSING:
        if (FarmStats_IsClosed() == 0 || FarmInfo_IsClosed() == 0) {
            return;
        }
        Task_End(Task_GetCurrent());
        return;
    }
}
