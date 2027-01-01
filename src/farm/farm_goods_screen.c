/* ov06 0x02292DC4-0x022930E8, 6 functions, variable at 0x02298B4C.
 * FarmGoodsScreen_: the screen "Set of Goods" of the farm computer: the list of the farm goods on the sub screen (GoodsList_,
 * goods_list.c), the panel about them on the main screen (GoodsInfo_, goods_info.c). It does what the player has chosen there.
 * (GoodsScreen_ in scene_switch.c is another one, the screen for new goods.) */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"

/* ---- constants ---- */

/* FarmGoodsScreenTask.state */
enum {
    SCREEN_START = 0,
    SCREEN_OPEN_INFO = 5,
    SCREEN_CHOOSE = 10,
    SCREEN_CLOSE_LIST = 20,             /* after a change the list is opened anew */
    SCREEN_REOPEN_LIST = 30,
    SCREEN_CLOSE = 100,
    SCREEN_CLOSING = 110
};

enum {
    NO_GOODS = -1,
    SOUND_GOODS_CHANGED = 0x8b,
    WAIT_FRAMES = 10,                   /* so long after the last key or touch the panel shows the goods */
    TASK_PRIORITY = 0x110
};

/* ---- types ---- */

/* The task */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 state;                          /* 0x1c: SCREEN_START... */
    SaveFarm *farm;                     /* 0x20: 0 = only look at the goods and destroy them */
    s32 shownKind;                      /* 0x24: goods in the panel, NO_GOODS */
    s32 wait;                           /* 0x28: frames */
    s32 goodsId;                        /* 0x2c: SaveItem.id of the goods that were chosen last */
    s32 order;                          /* 0x30: GOODS_BY_... */
} FarmGoodsScreenTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

FarmGoodsScreenTask *FarmGoodsScreen_GetTask(void);
void FarmGoodsScreen_Init(FarmGoodsScreenTask *task);

/* ---- variable ---- */

/* 0x02298B4C 0 = no screen */
s32 sFarmGoodsScreenTaskId;

/* ---- functions ---- */

/* 0x02292DC4 the task, 0 if there is none */
FarmGoodsScreenTask *FarmGoodsScreen_GetTask(void)
{
    if (sFarmGoodsScreenTaskId != 0) {
        return Task_GetById(sFarmGoodsScreenTaskId);
    }
    return 0;
}

/* 0x02292DE8 opens the screen. farm: SaveFarm, or 0 from the farm page of the main menu (main_menu_farm.c) */
void FarmGoodsScreen_Open(void *farm)
{
    FarmGoodsScreenTask *task = Task_Create(FarmGoodsScreen_Task, TASK_PRIORITY);

    task->onEnd = FarmGoodsScreen_End;
    task->farm = farm;
    task->shownKind = NO_GOODS;
    FarmGoodsScreen_Init(task);
    sFarmGoodsScreenTaskId = Task_GetId(task);
}

/* 0x02292E38 1 when the screen is gone */
s32 FarmGoodsScreen_IsClosed(void)
{
    return sFarmGoodsScreenTaskId == 0;
}

/* 0x02292E54 */
void FarmGoodsScreen_Init(FarmGoodsScreenTask *task)
{
    task->state = SCREEN_START;
    task->goodsId = 0;
    task->order = GOODS_BY_FARM;
}

/* 0x02292E68 runs when the task ends */
void FarmGoodsScreen_End(void)
{
    Task_GetCurrent();
    sFarmGoodsScreenTaskId = 0;
}

/* 0x02292E84 shows the goods under the cursor; sets, removes or destroys them, also on the farm map, and opens the list anew */
void FarmGoodsScreen_Task(void)
{
    FarmGoodsScreenTask *task = FarmGoodsScreen_GetTask();
    s32 result;                         /* also the kind of the goods */

    switch (task->state) {
    case SCREEN_START:
        GoodsList_Open(task->farm, task->order, task->goodsId);
        task->state = SCREEN_OPEN_INFO;
        return;
    case SCREEN_OPEN_INFO:
        GoodsInfo_Open(task->farm, 8, 10, 0);
        GoodsInfo_Show(task->shownKind);
        task->state = SCREEN_CHOOSE;
        return;
    case SCREEN_CHOOSE:
        if ((Keys_Held() & KEYS_ALL_DIRECTIONS) == 0 && Touch_IsHeld() == 0) {
            if (task->wait > 0) {
                task->wait--;
            }
        } else {
            task->wait = WAIT_FRAMES;
        }
        if (task->wait == 0) {
            result = GoodsList_GetKind();
            if (result != task->shownKind) {
                GoodsInfo_Show(result);
                task->shownKind = result;
            }
        }
        result = GoodsList_GetResult();
        if (result == GOODS_LIST_BACK) {
            task->state = SCREEN_CLOSE;
            return;
        }
        /* anything but the three between GOODS_LIST_SET and GOODS_LIST_DESTROY; the ROM tests it with one comparison */
        if ((u32)(result - GOODS_LIST_SET) > GOODS_LIST_DESTROY - GOODS_LIST_SET) {
            return;
        }
        task->goodsId = GoodsList_GetGoodsId();
        task->order = GoodsList_GetOrder();
        if (task->farm != 0) {
            FarmMap_HideGoods();
            FarmMap_HideMembers();
        }
        if (result == GOODS_LIST_SET) {
            Farm_AddGoods(task->farm, task->goodsId);
        } else if (result == GOODS_LIST_REMOVE) {
            Farm_RemoveGoods(task->goodsId);
        } else if (result == GOODS_LIST_DESTROY) {
            Goods_Remove(task->goodsId);
            task->goodsId = 0;
        }
        Sound_PlayEffect(SOUND_GOODS_CHANGED);
        if (task->farm != 0) {
            FarmMap_ShowGoods(task->farm->goods, gSaveData.farmGoods);
            FarmMap_ShowMembers(task->farm->members, gSaveData.digimon, FARM_MAP_SHUFFLED);
        }
        GoodsList_Close();
        task->state = SCREEN_CLOSE_LIST;
        return;
    case SCREEN_CLOSE_LIST:
        if (GoodsList_IsClosed() == 0) {
            return;
        }
        GoodsInfo_UpdateFarm();
        GoodsInfo_Show(NO_GOODS);
        task->shownKind = NO_GOODS;
        task->state = SCREEN_REOPEN_LIST;
        return;
    case SCREEN_REOPEN_LIST:
        GoodsList_Open(task->farm, task->order, task->goodsId);
        task->state = SCREEN_CHOOSE;
        return;
    case SCREEN_CLOSE:
        GoodsInfo_Close();
        GoodsList_Close();
        task->state = SCREEN_CLOSING;
        return;
    case SCREEN_CLOSING:
        if (GoodsInfo_IsClosed() == 0 || GoodsList_IsClosed() == 0) {
            return;
        }
        Task_EndById(sFarmGoodsScreenTaskId);
        return;
    }
}
