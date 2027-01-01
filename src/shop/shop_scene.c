/* From the map to a shop and back. arm9, 10 functions, 0x020D9D24-0x020DA278.
 *
 *   ShopScene_   closes the map, loads the overlay of the shops, starts one of them, and opens the map again afterwards
 *   FarmShop_, GoodsShop_, ItemShop_, EquipShop_
 *                here only _Start and _Task of each; _Init, _Main and _Exit are in shop_screens.c (overlay 9) */

#include "types.h"
#include "shared/characters.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/maps.h"
#include "shared/script.h"
#include "shared/shop.h"
#include "shared/sprites.h"

/* ShopSceneTask.step */
enum {
    SCENE_STEP_FADE_OUT = 0,
    SCENE_STEP_SAVE_CHARACTERS = 1,
    SCENE_STEP_CLEAR = 2,
    SCENE_STEP_START_SHOP = 3,
    SCENE_STEP_SHOP = 4,
    SCENE_STEP_END = 5
};

/* ShopTask.taskStep */
enum {
    SHOP_STEP_INIT = 0,
    SHOP_STEP_MAIN = 1,
    SHOP_STEP_EXIT = 2,
    SHOP_STEP_DONE = 3
};

/* gShopScene */
enum {
    SCENE_SHOP_NUMBER = 0,
    SCENE_PROGRESS = 1,         /* one of the next three */

    PROGRESS_RUNNING = 0,
    PROGRESS_SHOP_CLOSED = 1,   /* set by the task of the shop */
    PROGRESS_OVER = 2           /* the map is back */
};

/* the task of ShopScene_Task */
typedef struct ShopSceneTask {
    u8 pad0[0x1c];
    s32 step;                   /* 0x1c */
    s32 framesLeft;             /* 0x20: waits so long before the next step */
} ShopSceneTask;

/* The task of each shop. Its first part is `Shop` in shop_screens.c; here stand only the fields that this file uses. */
enum {
    SHOP_TASK_SIZE = 280        /* bytes */
};

typedef struct Shop {
    u8 pad0[0x78];
    u16 state;                  /* 0x78 */
    u16 taskStep;               /* 0x7a */
    u8 pad7c[0x18];
    u16 shopNumber;             /* 0x94 */
} ShopTask;

void FarmShop_Start(void);
void FarmShop_Task(void);
void GoodsShop_Start(void);
void GoodsShop_Task(void);
void ItemShop_Start(void);
void ItemShop_Task(void);
void EquipShop_Start(void);
void EquipShop_Task(void);

/* 0x021F81D0 SCENE_SHOP_NUMBER, SCENE_PROGRESS */
u8 gShopScene[2];

/* 0x020D9D24 chooses the shop that the next ShopScene_Task opens (GOODS_SHOP_FIRST ...). */
void ShopScene_SetShop(u8 shopNumber)
{
    gShopScene[SCENE_SHOP_NUMBER] = shopNumber;
}

/* 0x020D9D34 the task: closes the map, opens the shop, opens the map again when the shop is closed. */
void ShopScene_Task(void)
{
    ShopSceneTask *task = Task_GetCurrent();

    if (task->framesLeft > 0) {
        task->framesLeft--;
        return;
    }
    switch (task->step) {
    case SCENE_STEP_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, 0, 0, 4);
        gShopScene[SCENE_PROGRESS] = PROGRESS_RUNNING;
        task->framesLeft = 32;
        task->step++;
        return;
    case SCENE_STEP_SAVE_CHARACTERS:
        Map_Save();
        Character_SaveAll();
        task->step++;
        return;
    case SCENE_STEP_CLEAR:
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        task->step++;
        return;
    case SCENE_STEP_START_SHOP:
        Overlay_Load(OVERLAY_SHOP);
        if (gShopScene[SCENE_SHOP_NUMBER] < GOODS_SHOP_FIRST) {
            FarmShop_Start();
        } else if (gShopScene[SCENE_SHOP_NUMBER] < EQUIP_SHOP_FIRST) {
            GoodsShop_Start();
        } else if (gShopScene[SCENE_SHOP_NUMBER] < ITEM_SHOP_FIRST) {
            EquipShop_Start();
        } else if (gShopScene[SCENE_SHOP_NUMBER] <= ITEM_SHOP_END) {
            ItemShop_Start();
        }
        task->step++;
        return;
    case SCENE_STEP_SHOP:
        if (gShopScene[SCENE_PROGRESS] != PROGRESS_SHOP_CLOSED) {
            return;
        }
        Overlay_Load(OVERLAY_MAP);
        Overlay_Load(OVERLAY_OV06);
        Screen_ClearMain();
        Screen_ClearSub();
        Map_Restore();
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        task->step++;
        return;
    case SCENE_STEP_END:
        if (Palette_IsAnyFading() != 0) {
            return;
        }
        Map_StartColorsSub();
        Task_End(task);
        gShopScene[SCENE_PROGRESS] = PROGRESS_OVER;
        gShopScene[SCENE_SHOP_NUMBER] = 0;
        Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MAP_BACK);
        break;
    }
}

/* 0x020D9FA8 opens the shop for farm islands and their boards. */
void FarmShop_Start(void)
{
    ShopTask *shop = Task_Create(FarmShop_Task, SHOP_TASK_SIZE);

    shop->state = 0;
    shop->taskStep = SHOP_STEP_INIT;
    shop->shopNumber = gShopScene[SCENE_SHOP_NUMBER];
    Screen_ClearMain();
    Screen_ClearSub();
    Palette_LockMain();
    Palette_LockSub();
}

/* 0x020D9FEC the task of the farm shop: _Init, then _Main every frame until the player leaves, then _Exit. */
void FarmShop_Task(void)
{
    ShopTask *shop = Task_GetCurrent();

    switch (shop->taskStep) {
    case SHOP_STEP_INIT:
        FarmShop_Init(shop);
        shop->taskStep = SHOP_STEP_MAIN;
        break;
    case SHOP_STEP_MAIN:
        if (FarmShop_Main(shop) != 0) {
            shop->taskStep = SHOP_STEP_EXIT;
        }
        break;
    case SHOP_STEP_EXIT:
        FarmShop_Exit(shop);
        shop->taskStep = SHOP_STEP_DONE;
        gShopScene[SCENE_PROGRESS] = PROGRESS_SHOP_CLOSED;
        break;
    case SHOP_STEP_DONE:
        break;
    }
}

/* 0x020DA05C opens the shop for farm goods. */
void GoodsShop_Start(void)
{
    ShopTask *shop = Task_Create(GoodsShop_Task, SHOP_TASK_SIZE);

    shop->state = 0;
    shop->taskStep = SHOP_STEP_INIT;
    shop->shopNumber = gShopScene[SCENE_SHOP_NUMBER];
    Screen_ClearMain();
    Screen_ClearSub();
    Palette_LockMain();
    Palette_LockSub();
}

/* 0x020DA0A0 the task of the goods shop, as FarmShop_Task. */
void GoodsShop_Task(void)
{
    ShopTask *shop = Task_GetCurrent();

    switch (shop->taskStep) {
    case SHOP_STEP_INIT:
        GoodsShop_Init(shop);
        shop->taskStep = SHOP_STEP_MAIN;
        break;
    case SHOP_STEP_MAIN:
        if (GoodsShop_Main(shop) != 0) {
            shop->taskStep = SHOP_STEP_EXIT;
        }
        break;
    case SHOP_STEP_EXIT:
        GoodsShop_Exit(shop);
        shop->taskStep = SHOP_STEP_DONE;
        gShopScene[SCENE_PROGRESS] = PROGRESS_SHOP_CLOSED;
        break;
    case SHOP_STEP_DONE:
        break;
    }
}

/* 0x020DA110 opens the shop for items. */
void ItemShop_Start(void)
{
    ShopTask *shop = Task_Create(ItemShop_Task, SHOP_TASK_SIZE);

    shop->state = 0;
    shop->taskStep = SHOP_STEP_INIT;
    shop->shopNumber = gShopScene[SCENE_SHOP_NUMBER];
    Screen_ClearMain();
    Screen_ClearSub();
    Palette_LockMain();
    Palette_LockSub();
}

/* 0x020DA154 the task of the item shop, as FarmShop_Task. */
void ItemShop_Task(void)
{
    ShopTask *shop = Task_GetCurrent();

    switch (shop->taskStep) {
    case SHOP_STEP_INIT:
        ItemShop_Init(shop);
        shop->taskStep = SHOP_STEP_MAIN;
        break;
    case SHOP_STEP_MAIN:
        if (ItemShop_Main(shop) != 0) {
            shop->taskStep = SHOP_STEP_EXIT;
        }
        break;
    case SHOP_STEP_EXIT:
        ItemShop_Exit(shop);
        shop->taskStep = SHOP_STEP_DONE;
        gShopScene[SCENE_PROGRESS] = PROGRESS_SHOP_CLOSED;
        break;
    case SHOP_STEP_DONE:
        break;
    }
}

/* 0x020DA1C4 opens the shop for equipment. */
void EquipShop_Start(void)
{
    ShopTask *shop = Task_Create(EquipShop_Task, SHOP_TASK_SIZE);

    shop->state = 0;
    shop->taskStep = SHOP_STEP_INIT;
    shop->shopNumber = gShopScene[SCENE_SHOP_NUMBER];
    Screen_ClearMain();
    Screen_ClearSub();
    Palette_LockMain();
    Palette_LockSub();
}

/* 0x020DA208 the task of the equipment shop, as FarmShop_Task. */
void EquipShop_Task(void)
{
    ShopTask *shop = Task_GetCurrent();

    switch (shop->taskStep) {
    case SHOP_STEP_INIT:
        EquipShop_Init(shop);
        shop->taskStep = SHOP_STEP_MAIN;
        break;
    case SHOP_STEP_MAIN:
        if (EquipShop_Main(shop) != 0) {
            shop->taskStep = SHOP_STEP_EXIT;
        }
        break;
    case SHOP_STEP_EXIT:
        EquipShop_Exit(shop);
        shop->taskStep = SHOP_STEP_DONE;
        gShopScene[SCENE_PROGRESS] = PROGRESS_SHOP_CLOSED;
        break;
    case SHOP_STEP_DONE:
        break;
    }
}
