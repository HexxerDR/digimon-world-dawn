/* arm9 0x020E3F18-0x020E5CBC, 28 functions:
 * - FarmsExchange_: for Digimon Matching the two consoles send each other their Digimon, farms and goods
 * - PartnerFarm_: the player walks over a farm of the partner and chooses the Digimon to match
 * - QuestMenu_: starts the quest menu of overlay 0 for the script command scene
 * - WayBlocks_: flags that put walls into the way on the maps, so that some places can only be reached during or after a quest: the
 *   scripts of the maps place the characters 744, 745 (walls of purple circuit plates) or 729, without a script, if such a flag is
 *   on. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/nitro_sdk.h"
#include "shared/quest.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* FarmsExchangeTask.state */
enum {
    EXCHANGE_FADE_IN = 0,
    EXCHANGE_WAIT_FOR_PARTNER = 1,
    EXCHANGE_SHOW_MOVING = 100,         /* "Moving to ...'s Farm Island" */
    EXCHANGE_MOVING = 101,
    EXCHANGE_SEND = 200,
    EXCHANGE_SENDING = 201,
    EXCHANGE_RECEIVING = 202,
    EXCHANGE_SHOW_ARRIVED = 300,        /* "Arrived at ...'s Farm Island!" */
    EXCHANGE_ARRIVED = 301,
    EXCHANGE_FADE_OUT = 500,            /* an error of the connection leads here from every state before it */
    EXCHANGE_CLOSE = 501,
    EXCHANGE_END = 502
};

/* PartnerFarmTask.state */
enum {
    VISIT_OPEN = 0,
    VISIT_START_FARM = 1,               /* every menu comes back here */
    VISIT_FARM = 1000,
    VISIT_OPEN_MENU = 2000,
    VISIT_MENU = 2001,
    VISIT_MENU_DONE = 2002,
    VISIT_OPEN_DIGIMON_MENU = 3000,
    VISIT_DIGIMON_MENU = 3001,
    VISIT_DIGIMON_MENU_DONE = 3002,
    VISIT_MATCH_UP = 3003,
    VISIT_REFUSE_FULL = 3010,           /* there is no free place for the DigiEgg */
    VISIT_REFUSE_EGG = 3011,            /* "DigiEggs cannot be matched with." */
    VISIT_REFUSE_WAIT = 3012,
    VISIT_CLOSE_FOR_LINEAGE = 4000,
    VISIT_OPEN_LINEAGE = 4001,
    VISIT_LINEAGE = 4002,
    VISIT_CLOSE_FOR_EGGS = 5000,
    VISIT_OPEN_EGGS = 5001,
    VISIT_EGGS = 5002,
    VISIT_FADE_OUT = 7000,
    VISIT_CLOSE = 7001,
    VISIT_CLOSED = 7002,
    VISIT_END = 7003
};

/* gPartnerFarmResult; 0 = the task still runs */
enum {
    RESULT_CHANGE_FARM = 1,
    RESULT_OWN_DIGIMON = 2,
    RESULT_CHOSEN = 4
};

/* Answers of PartnerFarm_UpdateFarm */
enum {
    FARM_NOTHING = 0,
    FARM_DIGIMON = 1,                   /* the Digimon under the pointer was chosen */
    FARM_MENU = 2
};

/* PartnerFarmTask.menuChoice: rows of system text 0xbe */
enum {
    MENU_CHANGE_FARM = 0,
    MENU_OWN_EGGS = 1,
    MENU_OWN_DIGIMON = 2,
    MENU_BACK = 3,
    MENU_ROWS = 4
};

/* PartnerFarmTask.digimonMenuChoice: rows of system text 0xbf */
enum {
    DIGIMON_MENU_MATCH_UP = 0,
    DIGIMON_MENU_LINEAGE = 1,
    DIGIMON_MENU_BACK = 2,
    DIGIMON_MENU_ROWS = 3
};

/* PartnerFarmTask.menuStep, digimonMenuStep */
enum {
    MENU_STEP_SLIDE_IN = 0,
    MENU_STEP_SLIDING = 1,
    MENU_STEP_CHOOSE = 2,
    MENU_STEP_SLIDE_OUT = 3
};

enum {
    PARTY_TAG = 1,                      /* last parameter of Link_Send; every block of these files has it */
    ARRIVED_TIME = 300                  /* frames */
};

/* Places of the hint and of the two menus: pixels for sprites, tiles for windows */
enum {
    HINT_TOP_Y = 1,                     /* tiles */
    HINT_BOTTOM_Y = 19,
    POINTER_NEAR_TOP = 48,              /* pixels: above it the hint goes to the bottom */
    POINTER_NEAR_BOTTOM = 144,          /* below it the hint goes to the top */
    MENU_BUTTON_X = 256,                /* pixels */
    MENU_BUTTON_TOP_Y = 40,             /* while the hint is at the bottom */
    MENU_BUTTON_BOTTOM_Y = 192,         /* while the hint is at the top */

    MENU_WIDTH = 13,                    /* tiles */
    MENU_HEIGHT = 10,
    MENU_Y = 7,
    MENU_X = 17,                        /* menu of the farm */
    MENU_X_OUTSIDE = 32,
    DIGIMON_MENU_X = 2,                 /* menu of a Digimon */
    DIGIMON_MENU_X_OUTSIDE = -15,

    MENU_ROW_HEIGHT = 16,               /* pixels */
    MENU_CURSOR_Y = 64
};

/* graphics of windows, images of sprites and system texts */
enum {
    GRAPHIC_HINT = 0x65,
    GRAPHIC_MENU = 0x9f,

    IMAGE_MENU_BUTTON = 0x21f,          /* X button and "Menu" */

    SYSTEM_TEXT_TOO_MANY_DIGIMON = 0x47,
    SYSTEM_TEXT_FARM_MENU = 0xbe,       /* Change Farms, My DigiEggs, My Digimon, Back */
    SYSTEM_TEXT_DIGIMON_MENU = 0xbf,    /* Match Up, View Lineage, Back */
    SYSTEM_TEXT_CHOOSE_DIGIMON = 0x183
};

/* The flags of the way blocks: those that the maps ask for, and behind them a copy of each that outlasts a quest */
enum {
    FLAG_WAY_BLOCKS = 3700,
    WAY_BLOCK_COUNT = 201,
    WAY_BLOCKS_KEPT = 203,              /* from a flag to its copy */
    FLAG_WAY_BLOCKS_KEPT = 3903,
    WAY_BLOCKS_OPENING = 148,           /* the first ones: a quest can only take them away for good */
    FLAG_WAY_BLOCKS_CLOSING = 3848,     /* the others: a quest can only add them for good */
    WAY_BLOCKS_CLOSING = 53,
    WAY_BLOCKS_END = -1                 /* end of a list */
};

/* ---- types ---- */

/* the task FarmsExchange_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    s32 state;
    s32 wait;                   /* frames that the last message still stays */
    WirelessParty *mine;        /* what is sent */
    s32 received;               /* 1 = the block of the partner has arrived */
} FarmsExchangeTask;

/* the task PartnerFarm_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    s32 state;
    s32 result;                 /* written only */
    DigimonData **chosen;       /* where the caller wants the chosen Digimon */
    SaveFarm *farm;
    DigimonData *digimon;       /* all Digimon and goods of the partner */
    SaveItem *goods;
    s16 pointerX;               /* where the pointer stood on the farm, -1 = nowhere yet */
    s16 pointerY;
    s8 hintGraphic;             /* "Choose Digimon to match." */
    u8 hintWindow;
    s8 hintAtBottom;            /* 1 = the hint stands at the lower edge, because the pointer is near the upper one */
    u8 pad3B;
    s32 menuButton;             /* sprite */
    s8 menuGraphic;
    u8 menuWindow;
    s8 menuStep;                /* MENU_STEP_ */
    s8 menuChoice;
    s32 menuCursor;             /* group of sprites, -1 = none */
    s32 shownMember;            /* place on the farm of the Digimon in the panel, -1 = none */
    s32 pointedMember;          /* the one under the pointer */
    s8 digimonMenuGraphic;
    u8 digimonMenuWindow;
    s8 digimonMenuStep;
    s8 digimonMenuChoice;
    s32 digimonMenuCursor;
    u32 nextResult;             /* RESULT_, becomes gPartnerFarmResult at the end */
} PartnerFarmTask;

/* ---- the functions of this file ---- */

void *FarmsExchange_GetTask(void);
void FarmsExchange_OnReceive(void);
void FarmsExchange_Init(FarmsExchangeTask *task, s32 keepNames);
void FarmsExchange_End(void);
void FarmsExchange_Task(void);
void PartnerFarm_Init(PartnerFarmTask *task);
void PartnerFarm_End(void);
void PartnerFarm_Task(void);
void PartnerFarm_OpenHint(PartnerFarmTask *task);
s32 PartnerFarm_UpdateFarm(PartnerFarmTask *task);
void PartnerFarm_CloseHint(PartnerFarmTask *task);
void PartnerFarm_OpenMenu(PartnerFarmTask *task);
s32 PartnerFarm_UpdateMenu(PartnerFarmTask *task);
void PartnerFarm_CloseMenu(PartnerFarmTask *task);
void PartnerFarm_OpenDigimonMenu(PartnerFarmTask *task);
s32 PartnerFarm_UpdateDigimonMenu(PartnerFarmTask *task);
void PartnerFarm_CloseDigimonMenu(PartnerFarmTask *task);
DigimonData *PartnerFarm_GetMember(PartnerFarmTask *task, s32 place);

/* ---- tables and variables ---- */

/* The first rows of the two menus for the pen; two variables (each is loaded as a whole; equal size: reverse order) */
/* 0x0211CCD4 */
const Box8 gPartnerDigimonMenuTouchRow = {3, 8, 11, 2};
/* 0x0211CCD0 */
const Box8 gPartnerFarmMenuTouchRow = {18, 8, 11, 2};
/* 0x0211CCD8 The way blocks that are there when a game begins. 3875 stands twice, in the original too */
const s16 gNewGameWayBlocks[45] = {
    3779, 3780, 3785, 3848, 3870, 3849, 3850, 3871,
    3872, 3851, 3873, 3855, 3874, 3875, 3875, 3877,
    3857, 3858, 3879, 3880, 3881, 3882, 3856, 3883,
    3860, 3884, 3864, 3865, 3885, 3886, 3866, 3887,
    3867, 3888, 3868, 3899, 3900, 3852, 3897, 3898,
    3869, 3861, 3862, 3863, WAY_BLOCKS_END,
};
/* 0x0212F9E4 RESULT_ of the last visit, 0 while one runs */
u32 gPartnerFarmResult = 0xffffffff;
/* 0x0212F9E8 Left and right half of the cursor of the menu of the farm */
SpriteEntry gPartnerFarmMenuCursor[2] = {
    {IMAGE_MARK, 152, MENU_CURSOR_Y, 4, 0, 0, 1, 0, ANIM_FOREVER, 0},
    {IMAGE_MARK, 224, MENU_CURSOR_Y, 4, 0, 0, 1, 2, ANIM_FOREVER, 0},
};
/* 0x0212FA08 The same for the menu of a Digimon */
SpriteEntry gPartnerDigimonMenuCursor[2] = {
    {IMAGE_MARK, 32, MENU_CURSOR_Y, 4, 0, 0, 1, 0, ANIM_FOREVER, 0},
    {IMAGE_MARK, 104, MENU_CURSOR_Y, 4, 0, 0, 1, 2, ANIM_FOREVER, 0},
};
/* equal size, no value: reverse order of definition */
/* 0x021FA8C8 Number of the task PartnerFarm_Task, 0 = none */
u32 gPartnerFarmTask;
/* 0x021FA8C4 Number of the task FarmsExchange_Task, 0 = none */
u32 gFarmsExchangeTask;

/* ---- functions: the exchange of the farms ---- */

/* 0x020E3F18 The task, or NULL */
void *FarmsExchange_GetTask(void)
{
    if (gFarmsExchangeTask != 0) {
        return Task_GetById(gFarmsExchangeTask);
    }
    return NULL;
}

/* 0x020E3F3C The session calls it when a block has arrived: keeps the Digimon, farms and goods of the partner */
void FarmsExchange_OnReceive(void)
{
    FarmsExchangeTask *task = FarmsExchange_GetTask();
    void *block;

    if (task == NULL) {
        return;
    }
    block = Session_GetReceived();
    MI_CpuCopy8(block, LinkPartner_GetFarms(), sizeof(WirelessParty));
    ((WirelessParty *)LinkPartner_GetFarms())->received = 1;
    task->received = 1;
}

/* 0x020E3F80 Starts the exchange. keepNames: 0 = the partner does not get the names that the player has given */
void FarmsExchange_Start(s32 keepNames)
{
    FarmsExchangeTask *task = Task_Create((void *)FarmsExchange_Task, 0x110);

    task->onEnd = FarmsExchange_End;
    task->state = EXCHANGE_FADE_IN;
    FarmsExchange_Init(task, keepNames);
    gFarmsExchangeTask = Task_GetId(task);
}

/* 0x020E3FD0 1 = the exchange is over; Link_HasFailed then tells whether it was broken off */
s32 FarmsExchange_IsOver(void)
{
    return gFarmsExchangeTask == 0;
}

/* 0x020E3FEC Clears the screens, fills the block from the save data and sets the receive function. Without keepNames farms, Digimon
 * and the names in their lineage get their usual names. */
void FarmsExchange_Init(FarmsExchangeTask *task, s32 keepNames)
{
    s32 i;
    WirelessParty *party;
    s32 farmOffset;             /* bytes */
    s32 farm;
    s32 digimonOffset;          /* bytes */
    s32 digimon;
    u16 *name;

    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(11);
    reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
    for (i = 0; i < 4; i++) {
        Background_SetScrollMain(i, 0, 0);
        Background_SetScrollSub(i, 0, 0);
    }
    Window_SetLayersMain(0, 1);
    Window_SetLayersSub(0, 1);
    LinkDialog_SetStyle(1, 0, 2);
    LinkDialog_SetTextTable(LINK_TEXTS_WIRELESS);
    Font_LoadSub(FONT_00, -1, 15);
    party = HeapAlloc(sizeof(WirelessParty), 4);
    task->mine = party;
    MI_CpuFill8(party, 0, sizeof(WirelessParty));
    MI_CpuCopy8(gSaveData.digimon, task->mine->digimon, sizeof(task->mine->digimon));
    MI_CpuCopy8(gSaveData.farms, task->mine->farms, sizeof(task->mine->farms));
    MI_CpuCopy8(gSaveData.farmGoods, task->mine->goods, sizeof(task->mine->goods));
    if (keepNames == 0) {
        /* the two loops count the byte offset beside the number: with farms[n] and digimon[n] the bytes differ */
        for (farmOffset = farm = 0; farm < SAVE_FARM_COUNT; farm++, farmOffset += sizeof(SaveFarm)) {
            WirelessParty *mine = task->mine;

            if (((WirelessParty *)((u8 *)mine + farmOffset))->farms[0].id == 0) {
                break;
            }
            name = Farm_GetBoardName(Farm_GetTerrain((u8 *)mine->farms + farmOffset));
            Farm_SetName((u8 *)task->mine->farms + farmOffset, name);
        }
        for (digimonOffset = digimon = 0; digimon < MAX_DIGIMON; digimon++, digimonOffset += sizeof(DigimonData)) {
            u8 *list = (u8 *)task->mine->digimon;

            if (((DigimonData *)(list + digimonOffset))->id != 0) {
                Digimon_ResetName((DigimonData *)(list + digimonOffset));
                Lineage_ReplaceNames(Digimon_GetLineage((DigimonData *)(list + digimonOffset)));
            }
        }
    }
    Link_SetReceiver((void *)FarmsExchange_OnReceive);
    task->received = 0;
    LinkIcon_Create(LINK_ICON_SAME, LINK_ICON_BOTTOM_RIGHT, 0);
    task->state = EXCHANGE_FADE_IN;
}

/* 0x020E4228 End function of the task: block, receive function, icon, font, screens */
void FarmsExchange_End(void)
{
    FarmsExchangeTask *task = Task_GetCurrent();

    if (task->mine != NULL) {
        HeapFree(task->mine);
        task->mine = NULL;
    }
    Link_SetReceiver(NULL);
    LinkIcon_Delete();
    Font_ReleaseSub(FONT_00);
    Screen_ClearMain();
    Screen_ClearSub();
    gFarmsExchangeTask = 0;
}

/* 0x020E4294 "Moving to <partner>'s Farm Island" while the blocks are on their way, then "Arrived at <partner>'s Farm Island!" for
 * five seconds. An error of the connection marks the job as failed and closes the screen at once. */
void FarmsExchange_Task(void)
{
    FarmsExchangeTask *task = Task_GetCurrent();

    if (task->state < EXCHANGE_FADE_OUT && Link_GetErrors() != 0) {
        Link_SetFailed();
        LinkDialog_Close();
        task->state = EXCHANGE_FADE_OUT;
    }
    switch (task->state) {
    case EXCHANGE_FADE_IN:
        Backdrop_Start(0, 0, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = EXCHANGE_WAIT_FOR_PARTNER;
        break;
    case EXCHANGE_WAIT_FOR_PARTNER:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        if (Link_IsPartnerReady() != 0) {
            task->state = EXCHANGE_SHOW_MOVING;
        }
        break;
    case EXCHANGE_SHOW_MOVING:
        TextInsert_SetText(0, (u16 *)((WirelessProfile *)LinkPartner_GetProfile())->name);
        LinkDialog_ShowFull(WIRELESS_TEXT_MOVING_TO_FARM, LINK_DIALOG_NO_QUESTION);
        task->state = EXCHANGE_MOVING;
        break;
    case EXCHANGE_MOVING:
        if (LinkDialog_IsMoving() != 1 && Link_IsSending() != 1) {
            task->state = EXCHANGE_SEND;
        }
        break;
    case EXCHANGE_SEND:
        Link_Send(task->mine, sizeof(WirelessParty), PARTY_TAG);
        task->state = EXCHANGE_SENDING;
        break;
    case EXCHANGE_SENDING:
        if (Link_IsSending() != 1) {
            task->state = EXCHANGE_RECEIVING;
        }
        break;
    case EXCHANGE_RECEIVING:
        if (task->received != 0) {
            LinkDialog_Close();
            task->state = EXCHANGE_SHOW_ARRIVED;
        }
        break;
    case EXCHANGE_SHOW_ARRIVED:
        LinkDialog_ShowFull(WIRELESS_TEXT_ARRIVED_AT_FARM, LINK_DIALOG_NO_QUESTION);
        task->wait = ARRIVED_TIME;
        task->state = EXCHANGE_ARRIVED;
        break;
    case EXCHANGE_ARRIVED:
        if (task->wait > 0) {
            task->wait--;
            return;
        }
        LinkDialog_Close();
        task->state = EXCHANGE_FADE_OUT;
        break;
    case EXCHANGE_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = EXCHANGE_CLOSE;
        break;
    case EXCHANGE_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) != 1 && Screen_IsFading(SCREEN_MAIN) != 1) {
            Backdrop_Stop();
            task->state = EXCHANGE_END;
        }
        break;
    case EXCHANGE_END:
        if (Backdrop_IsOver() != 0) {
            Task_EndById(gFarmsExchangeTask);
        }
        break;
    }
}

/* ---- functions: the visit to a farm of the partner ---- */

/* 0x020E4558 Starts the visit to a farm of the partner. chosen: gets the Digimon that the player chooses, else 0; digimon, goods:
 * all of the partner's; lastResult: of the visit before, has no effect. */
void PartnerFarm_Start(s32 lastResult, DigimonData **chosen, void *farm, void *digimon, void *goods)
{
    PartnerFarmTask *task = Task_Create((void *)PartnerFarm_Task, 0x114);

    task->onEnd = PartnerFarm_End;
    task->result = lastResult;
    task->chosen = chosen;
    task->farm = farm;
    task->digimon = digimon;
    task->goods = goods;
    task->result = 0;
    *task->chosen = NULL;
    task->hintGraphic = -1;
    task->hintWindow = NO_WINDOW;
    task->hintAtBottom = 0;
    task->menuButton = -1;
    task->menuGraphic = -1;
    task->menuWindow = NO_WINDOW;
    task->menuStep = MENU_STEP_SLIDE_IN;
    task->menuCursor = -1;
    task->shownMember = -1;
    task->pointedMember = -1;
    task->digimonMenuGraphic = -1;
    task->digimonMenuWindow = NO_WINDOW;
    task->digimonMenuStep = MENU_STEP_SLIDE_IN;
    task->digimonMenuCursor = -1;
    task->nextResult = 0;
    gPartnerFarmResult = 0;
    PartnerFarm_Init(task);
    gPartnerFarmTask = Task_GetId(task);
}

/* 0x020E4620 0 = the visit goes on, else RESULT_ */
u32 PartnerFarm_GetResult(void)
{
    return gPartnerFarmResult;
}

/* 0x020E4630 Screens, characters, fonts and the panel for the data of a Digimon */
void PartnerFarm_Init(PartnerFarmTask *task)
{
    s32 i;

    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(4);
    Screen_SetMode(5);
    reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
    for (i = 0; i < 4; i++) {
        Background_SetScrollMain(i, 0, 0);
        Background_SetScrollSub(i, 0, 0);
    }
    Window_SetLayersMain(0, 1);
    Window_SetLayersSub(0, 1);
    Character_StartSizedMain(256);
    Font_LoadMain(FONT_00, -1, 15);
    Font_LoadMain(FONT_B00, -1, 14);
    Font_LoadMain(FONT_S, -1, 13);
    Font_LoadMain(FONT_S2, -1, 12);
    Font_LoadMain(FONT_DG, -1, 11);
    Font_LoadSub(FONT_00, -1, 15);
    Font_LoadSub(FONT_B00, -1, 14);
    Font_LoadSub(FONT_S, -1, 15);
    Font_LoadSub(FONT_S2, -1, 15);
    DigimonInfo_OpenByIdMain(0, 2, 0);
    task->pointerX = -1;
    task->pointerY = -1;
    task->state = VISIT_OPEN;
    LinkDialog_SetStyle(1, 8, 12);
    LinkDialog_SetTextTable(LINK_TEXTS_SYSTEM);
}

/* 0x020E478C End function of the task: takes back what PartnerFarm_Init has made and gives the result out */
void PartnerFarm_End(void)
{
    PartnerFarmTask *task = Task_GetCurrent();
    u32 result;

    DigimonInfo_CloseMain();
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_B00);
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_B00);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
    Character_StopMain();
    result = task->nextResult;
    task->result = result;
    gPartnerFarmResult = result;
    gPartnerFarmTask = 0;
}

/* 0x020E4810 The farm on the lower screen, the data of the Digimon under the pointer on the upper one, and two menus: that of the
 * farm (change of the farm, own DigiEggs, own Digimon) and that of a Digimon (match up, lineage) */
void PartnerFarm_Task(void)
{
    PartnerFarmTask *task = Task_GetCurrent();
    s32 answer;
    s32 value;                  /* terrain of the farm, then the row of a menu */
    DigimonData *digimon;

    switch (task->state) {
    case VISIT_OPEN:
        Backdrop_Start(5, 0, 0);
        value = Farm_GetTerrain(task->farm);
        FarmMap_Open(value, FARM_MAP_SUB, 0);
        FarmMap_ShowGoods(task->farm->goods, task->goods);
        FarmMap_ShowMembers(task->farm->members, task->digimon, FARM_MAP_IN_ORDER);
        Sound_PlayMusic(BgmBoard_GetMusic(Farm_GetBgmBoard(task->farm)));
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = VISIT_START_FARM;
        return;
    case VISIT_START_FARM:
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        FarmMap_ShowCursor(FARM_MAP_USUAL_CURSOR, task->pointerX, task->pointerY);
        DigimonInfo_ShowMain(0);
        PartnerFarm_OpenHint(task);
        task->state = VISIT_FARM;
        return;
    case VISIT_FARM:
        answer = PartnerFarm_UpdateFarm(task);
        if (answer == FARM_NOTHING) {
            return;
        }
        FarmMap_GetCursorPos(0, &task->pointerX, &task->pointerY);
        FarmMap_HideCursor();
        PartnerFarm_CloseHint(task);
        if (answer == FARM_DIGIMON) {
            task->shownMember = -1;
            task->state = VISIT_OPEN_DIGIMON_MENU;
        } else if (answer == FARM_MENU) {
            task->shownMember = -1;
            task->state = VISIT_OPEN_MENU;
        }
        return;
    case VISIT_OPEN_MENU:
        PartnerFarm_OpenMenu(task);
        task->state = VISIT_MENU;
        return;
    case VISIT_MENU:
        if (PartnerFarm_UpdateMenu(task) >= 0) {
            task->state = VISIT_MENU_DONE;
        }
        return;
    case VISIT_MENU_DONE:
        PartnerFarm_CloseMenu(task);
        value = task->menuChoice;
        if (value == MENU_BACK) {
            task->state = VISIT_START_FARM;
            return;
        }
        if (value == MENU_OWN_EGGS) {
            task->state = VISIT_CLOSE_FOR_EGGS;
            return;
        }
        if (value == MENU_CHANGE_FARM) {
            task->nextResult = RESULT_CHANGE_FARM;
        } else if (value == MENU_OWN_DIGIMON) {
            task->nextResult = RESULT_OWN_DIGIMON;
        }
        task->state = VISIT_FADE_OUT;
        return;
    case VISIT_OPEN_DIGIMON_MENU:
        PartnerFarm_OpenDigimonMenu(task);
        task->state = VISIT_DIGIMON_MENU;
        return;
    case VISIT_DIGIMON_MENU:
        if (PartnerFarm_UpdateDigimonMenu(task) >= 0) {
            task->state = VISIT_DIGIMON_MENU_DONE;
        }
        return;
    case VISIT_DIGIMON_MENU_DONE:
        PartnerFarm_CloseDigimonMenu(task);
        value = task->digimonMenuChoice;
        if (value == DIGIMON_MENU_BACK) {
            task->state = VISIT_START_FARM;
        } else if (value == DIGIMON_MENU_LINEAGE) {
            task->state = VISIT_CLOSE_FOR_LINEAGE;
        } else if (value == DIGIMON_MENU_MATCH_UP) {
            task->state = VISIT_MATCH_UP;
        }
        return;
    case VISIT_MATCH_UP:
        digimon = PartnerFarm_GetMember(task, task->pointedMember);
        if (Digimon_CountOwned() == MAX_DIGIMON) {
            task->state = VISIT_REFUSE_FULL;
            return;
        }
        if (Digimon_GetFlags(digimon) & DIGIMON_MATCHING_EGG) {
            task->state = VISIT_REFUSE_EGG;
            return;
        }
        *task->chosen = digimon;
        task->nextResult = RESULT_CHOSEN;
        task->state = VISIT_FADE_OUT;
        return;
    case VISIT_REFUSE_FULL:
        Sound_PlayEffect(SOUND_ERROR);
        LinkDialog_Show(SYSTEM_TEXT_TOO_MANY_DIGIMON, LINK_DIALOG_NO_QUESTION);
        task->state = VISIT_REFUSE_WAIT;
        return;
    case VISIT_REFUSE_EGG:
        Sound_PlayEffect(SOUND_ERROR);
        LinkDialog_Show(SYSTEM_TEXT_NOT_WITH_EGG, LINK_DIALOG_NO_QUESTION);
        task->state = VISIT_REFUSE_WAIT;
        return;
    case VISIT_REFUSE_WAIT:
        if (LinkDialog_IsMoving() != 1 && LinkDialog_GetAnswer(0) != ANSWER_WAITING) {
            LinkDialog_Close();
            task->state = VISIT_START_FARM;
        }
        return;
    case VISIT_CLOSE_FOR_LINEAGE:
        DigimonInfo_CloseMain();
        FarmMap_HideMembers();
        task->state = VISIT_OPEN_LINEAGE;
        return;
    case VISIT_OPEN_LINEAGE:
        digimon = PartnerFarm_GetMember(task, task->pointedMember);
        FamilyTree_Open(digimon, 9, 9, 14, 10, FAMILY_TREE_OVER_MENU);
        task->state = VISIT_LINEAGE;
        return;
    case VISIT_LINEAGE:
        if (FamilyTree_IsOpen() == 1) {
            return;
        }
        DigimonInfo_OpenByIdMain(0, 2, 0);
        FarmMap_ShowMembers(task->farm->members, task->digimon, FARM_MAP_IN_ORDER);
        task->state = VISIT_START_FARM;
        return;
    case VISIT_CLOSE_FOR_EGGS:
        DigimonInfo_CloseMain();
        FarmMap_HideMembers();
        Font_ReleaseSub(FONT_B00);
        task->state = VISIT_OPEN_EGGS;
        return;
    case VISIT_OPEN_EGGS:
        EggList_Open(7, 8, 8, 8, EGG_LIST_WITH_INFO);
        task->state = VISIT_EGGS;
        return;
    case VISIT_EGGS:
        if (EggList_IsOpen() == 1) {
            return;
        }
        Font_LoadSub(FONT_B00, -1, 14);
        DigimonInfo_OpenByIdMain(0, 2, 0);
        FarmMap_ShowMembers(task->farm->members, task->digimon, FARM_MAP_IN_ORDER);
        task->state = VISIT_START_FARM;
        return;
    case VISIT_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = VISIT_CLOSE;
        return;
    case VISIT_CLOSE:
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        FarmMap_HideGoods();
        FarmMap_HideMembers();
        FarmMap_Close();
        Backdrop_Stop();
        task->state = VISIT_CLOSED;
        return;
    case VISIT_CLOSED:
        if (FarmMap_IsClosed() != 0 && Backdrop_IsOver() != 0) {
            task->state = VISIT_END;
        }
        return;
    case VISIT_END:
        Task_End(Task_GetCurrent());
        return;
    }
}

/* 0x020E4F14 Opens the window "Choose Digimon to match." and shows the menu button beside it */
void PartnerFarm_OpenHint(PartnerFarmTask *task)
{
    WindowDesc desc;
    s32 y;

    task->hintGraphic = WindowGraphic_LoadSub(GRAPHIC_HINT, NEW_TILES, 9);
    desc.flags = WINDOW_SUB;
    desc.x = 0;
    y = HINT_TOP_Y;
    if (task->hintAtBottom != 0) {
        y = HINT_BOTTOM_Y;
    }
    desc.y = (s16)y;
    desc.graphic = task->hintGraphic;
    desc.graphicX = 0;
    desc.graphicY = 8;
    desc.width = 32;
    desc.height = 4;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 56;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->hintWindow = Window_Open(&desc);
    Window_Get(task->hintWindow);
    Window_DrawText(task->hintWindow, 2, 1, 28, 2, Text_GetSystemText(SYSTEM_TEXT_CHOOSE_DIGIMON), 0, FONT_B00,
                    DRAW_WHITE | DRAW_CENTERED);
    task->menuButton = Sprite_CreateSub(IMAGE_MENU_BUTTON, MENU_BUTTON_X,
                                        (s16)(task->hintAtBottom == 0 ? MENU_BUTTON_BOTTOM_Y : MENU_BUTTON_TOP_Y), 3, 0);
    Sprite_SetAnimSub(task->menuButton, 0, ANIM_FOREVER);
    Sprite_SetPrioritySub(task->menuButton, 0);
    Sprite_SetOrderSub(task->menuButton, 3);
    task->pointedMember = -1;
}

/* 0x020E5064 One frame on the farm: moves the hint out of the way of the pointer, reads pen and keys (A or a second touch = the
 * Digimon under the pointer, X or the button = menu) and shows the data of that Digimon as soon as nothing is held any more.
 * Answer: FARM_ */
s32 PartnerFarm_UpdateFarm(PartnerFarmTask *task)
{
    s16 pointer[2] = {0, 0};    /* x, y on the screen */
    s32 openMenu = 0;
    s32 choose = 0;
    s32 answer = FARM_NOTHING;
    s32 member = FarmMap_GetSelected();
    u32 touchX;

    FarmMap_GetCursorScreenPos(pointer);
    if (pointer[1] < POINTER_NEAR_TOP && task->hintAtBottom != 1) {
        Window_MoveTo(task->hintWindow, 0, HINT_BOTTOM_Y);
        if (task->menuButton >= 0) {
            Sprite_SetPosSub(task->menuButton, MENU_BUTTON_X, MENU_BUTTON_TOP_Y);
        }
        task->hintAtBottom = 1;
    } else if (pointer[1] > POINTER_NEAR_BOTTOM && task->hintAtBottom != 0) {
        Window_MoveTo(task->hintWindow, 0, HINT_TOP_Y);
        if (task->menuButton >= 0) {
            Sprite_SetPosSub(task->menuButton, MENU_BUTTON_X, MENU_BUTTON_BOTTOM_Y);
        }
        task->hintAtBottom = 0;
    }
    if (Touch_IsHeld() != 0) {
        if (Touch_IsPressed() != 0) {
            touchX = Touch_GetX();
            if (Sprite_ContainsSub(task->menuButton, touchX, Touch_GetY()) != 0) {
                openMenu = 1;
            } else if (member >= 0 && member == task->pointedMember) {
                choose = 1;
            }
        }
    } else {
        if ((Keys_Pressed() & KEY_X) != 0) {
            openMenu = 1;
        }
        if ((Keys_Pressed() & KEY_A) != 0 && member >= 0 && member == task->pointedMember) {
            choose = 1;
        }
    }
    if (openMenu != 0) {
        Sound_PlayEffect(SOUND_CONFIRM);
        answer = FARM_MENU;
    }
    if (choose != 0) {
        Sound_PlayEffect(SOUND_CONFIRM);
        answer = FARM_DIGIMON;
    }
    if ((Input_IsHeld(INPUT_PEN | INPUT_DIRECTIONS | INPUT_L_R) == 0 || answer != FARM_NOTHING) &&
        task->shownMember != member) {
        if (member == -1) {
            DigimonInfo_ShowMain(0);
        } else {
            DigimonInfo_ShowMain(PartnerFarm_GetMember(task, member));
        }
        task->shownMember = member;
    }
    task->pointedMember = member;
    return answer;
}

/* 0x020E5240 Closes the window of PartnerFarm_OpenHint and takes the button away */
void PartnerFarm_CloseHint(PartnerFarmTask *task)
{
    if (task->hintWindow != NO_WINDOW) {
        Window_Close(task->hintWindow);
        task->hintWindow = NO_WINDOW;
    }
    if (task->hintGraphic >= 0) {
        Graphic_Release(task->hintGraphic);
        task->hintGraphic = -1;
    }
    if (task->menuButton >= 0) {
        Sprite_DeleteSub(task->menuButton);
        task->menuButton = -1;
    }
}

/* 0x020E5294 Opens the menu of the farm outside the right edge of the screen */
void PartnerFarm_OpenMenu(PartnerFarmTask *task)
{
    WindowDesc desc;

    task->menuGraphic = WindowGraphic_LoadSub(GRAPHIC_MENU, NEW_TILES, 11);
    desc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    desc.x = MENU_X_OUTSIDE;
    desc.y = MENU_Y;
    desc.graphic = task->menuGraphic;
    desc.graphicX = 19;
    desc.graphicY = 2;
    desc.width = MENU_WIDTH;
    desc.height = MENU_HEIGHT;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = 80;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->menuWindow = Window_Open(&desc);
    Window_DrawFrameTextColored(task->menuWindow, 2, 1, 10, 8, Text_GetSystemText(SYSTEM_TEXT_FARM_MENU), 0, 11, 3, FONT_00,
                                DRAW_NORMAL);
    task->menuStep = MENU_STEP_SLIDE_IN;
    task->menuChoice = MENU_CHANGE_FARM;
}

/* 0x020E5384 One frame of that menu: slides in, lets the player choose, slides out. Answer: the row at the end, -1 before */
s32 PartnerFarm_UpdateMenu(PartnerFarmTask *task)
{
    s32 answer = -1;

    switch (task->menuStep) {
    case MENU_STEP_SLIDE_IN:
        Window_SlideTo(task->menuWindow, MENU_X, MENU_Y, 2, 2);
        task->menuStep++;
        break;
    case MENU_STEP_SLIDING:
        if (Window_IsMoving(task->menuWindow) == 1) {
            break;
        }
        task->menuCursor = SpriteGroup_Create(gPartnerFarmMenuCursor, 2, 0, GROUP_SCREEN_SUB);
        SpriteGroup_MoveY(task->menuCursor, 0, task->menuChoice * MENU_ROW_HEIGHT + MENU_CURSOR_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->menuCursor, 1, task->menuChoice * MENU_ROW_HEIGHT + MENU_CURSOR_Y, MOVE_AT_ONCE);
        task->menuStep++;
        break;
    case MENU_STEP_CHOOSE: {
        s32 back = 0;
        s32 confirm = 0;
        s32 moved = 0;
        s32 row = task->menuChoice;
        s32 touchedRow;

        if (Touch_IsHeld() != 0) {
            u32 touchX = Touch_GetX();
            u32 touchY = Touch_GetY();

            touchedRow = Rows_FindAt(gPartnerFarmMenuTouchRow, MENU_ROWS, touchX, touchY);
            if (touchedRow >= 0 && row != touchedRow) {
                moved = 1;
            }
            if (Touch_IsPressed() != 0 && row == touchedRow) {
                confirm = 1;
                moved = 0;
                Sound_PlayEffect(SOUND_CONFIRM);
            }
            row = touchedRow;
        } else if (Keys_RepeatedUntilEnd(KEY_UP, row == 0) != 0) {
            row = (row + MENU_ROWS - 1) % MENU_ROWS;
            moved = 1;
        } else if (Keys_RepeatedUntilEnd(KEY_DOWN, row == MENU_ROWS - 1) != 0) {
            row = (row + MENU_ROWS + 1) % MENU_ROWS;
            moved = 1;
        } else if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->menuChoice = MENU_BACK;
            back = 1;
        } else if (Keys_Pressed() & KEY_A) {
            Sound_PlayEffect(SOUND_CONFIRM);
            confirm = 1;
        }
        if (confirm != 0 && task->menuChoice == MENU_BACK) {
            confirm = 0;
            back = 1;
        }
        if (moved != 0) {
            if (row != task->menuChoice) {
                Sound_PlayEffect(SOUND_CURSOR);
                task->menuChoice = row;
                SpriteGroup_MoveY(task->menuCursor, 0, task->menuChoice * MENU_ROW_HEIGHT + MENU_CURSOR_Y, MOVE_HALFWAY);
                SpriteGroup_MoveY(task->menuCursor, 1, task->menuChoice * MENU_ROW_HEIGHT + MENU_CURSOR_Y, MOVE_HALFWAY);
            }
        } else if (back != 0 || confirm != 0) {
            SpriteGroup_Delete(task->menuCursor);
            task->menuCursor = -1;
            Window_SlideTo(task->menuWindow, MENU_X_OUTSIDE, MENU_Y, 2, 2);
            task->menuStep++;
        }
        break;
    }
    case MENU_STEP_SLIDE_OUT:
        if (Window_IsMoving(task->menuWindow) != 1) {
            answer = task->menuChoice;
        }
        break;
    }
    return answer;
}

/* 0x020E5668 Closes the menu of the farm */
void PartnerFarm_CloseMenu(PartnerFarmTask *task)
{
    if (task->menuWindow != NO_WINDOW) {
        Window_Close(task->menuWindow);
        task->menuWindow = NO_WINDOW;
    }
    if (task->menuGraphic >= 0) {
        Graphic_Release(task->menuGraphic);
        task->menuGraphic = -1;
    }
}

/* 0x020E56A4 Opens the menu of a Digimon outside the left edge of the screen */
void PartnerFarm_OpenDigimonMenu(PartnerFarmTask *task)
{
    WindowDesc desc;

    task->digimonMenuGraphic = WindowGraphic_LoadSub(GRAPHIC_MENU, NEW_TILES, 11);
    desc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    desc.x = DIGIMON_MENU_X_OUTSIDE;
    desc.y = MENU_Y;
    desc.graphic = task->digimonMenuGraphic;
    desc.graphicX = 19;
    desc.graphicY = 2;
    desc.width = MENU_WIDTH;
    desc.height = MENU_HEIGHT;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = 80;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->digimonMenuWindow = Window_Open(&desc);
    Window_DrawFrameTextColored(task->digimonMenuWindow, 2, 1, 10, 8, Text_GetSystemText(SYSTEM_TEXT_DIGIMON_MENU), 0, 11, 3,
                                FONT_00, DRAW_NORMAL);
    task->digimonMenuStep = MENU_STEP_SLIDE_IN;
    task->digimonMenuChoice = DIGIMON_MENU_MATCH_UP;
}

/* 0x020E5794 One frame of that menu, as PartnerFarm_UpdateMenu */
s32 PartnerFarm_UpdateDigimonMenu(PartnerFarmTask *task)
{
    s32 answer = -1;

    switch (task->digimonMenuStep) {
    case MENU_STEP_SLIDE_IN:
        Window_SlideTo(task->digimonMenuWindow, DIGIMON_MENU_X, MENU_Y, 2, 2);
        task->digimonMenuStep++;
        break;
    case MENU_STEP_SLIDING:
        if (Window_IsMoving(task->digimonMenuWindow) == 1) {
            break;
        }
        task->digimonMenuCursor = SpriteGroup_Create(gPartnerDigimonMenuCursor, 2, 0, GROUP_SCREEN_SUB);
        SpriteGroup_MoveY(task->digimonMenuCursor, 0, task->digimonMenuChoice * MENU_ROW_HEIGHT + MENU_CURSOR_Y,
                          MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->digimonMenuCursor, 1, task->digimonMenuChoice * MENU_ROW_HEIGHT + MENU_CURSOR_Y,
                          MOVE_AT_ONCE);
        task->digimonMenuStep++;
        break;
    case MENU_STEP_CHOOSE: {
        s32 back = 0;
        s32 confirm = 0;
        s32 moved = 0;
        s32 row = task->digimonMenuChoice;
        s32 touchedRow;

        if (Touch_IsHeld() != 0) {
            u32 touchX = Touch_GetX();
            u32 touchY = Touch_GetY();

            touchedRow = Rows_FindAt(gPartnerDigimonMenuTouchRow, DIGIMON_MENU_ROWS, touchX, touchY);
            if (touchedRow >= 0 && row != touchedRow) {
                moved = 1;
            }
            if (Touch_IsPressed() != 0 && row == touchedRow) {
                confirm = 1;
                moved = 0;
                Sound_PlayEffect(SOUND_CONFIRM);
            }
            row = touchedRow;
        } else if (Keys_RepeatedUntilEnd(KEY_UP, row == 0) != 0) {
            row = (row + DIGIMON_MENU_ROWS - 1) % DIGIMON_MENU_ROWS;
            moved = 1;
        } else if (Keys_RepeatedUntilEnd(KEY_DOWN, row == DIGIMON_MENU_ROWS - 1) != 0) {
            row = (row + DIGIMON_MENU_ROWS + 1) % DIGIMON_MENU_ROWS;
            moved = 1;
        } else if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->digimonMenuChoice = DIGIMON_MENU_BACK;
            back = 1;
        } else if (Keys_Pressed() & KEY_A) {
            Sound_PlayEffect(SOUND_CONFIRM);
            confirm = 1;
        }
        if (confirm != 0 && task->digimonMenuChoice == DIGIMON_MENU_BACK) {
            confirm = 0;
            back = 1;
        }
        if (moved != 0) {
            if (row != task->digimonMenuChoice) {
                Sound_PlayEffect(SOUND_CURSOR);
                task->digimonMenuChoice = row;
                SpriteGroup_MoveY(task->digimonMenuCursor, 0, task->digimonMenuChoice * MENU_ROW_HEIGHT + MENU_CURSOR_Y,
                                  MOVE_HALFWAY);
                SpriteGroup_MoveY(task->digimonMenuCursor, 1, task->digimonMenuChoice * MENU_ROW_HEIGHT + MENU_CURSOR_Y,
                                  MOVE_HALFWAY);
            }
        } else if (back != 0 || confirm != 0) {
            SpriteGroup_Delete(task->digimonMenuCursor);
            task->digimonMenuCursor = -1;
            Window_SlideTo(task->digimonMenuWindow, DIGIMON_MENU_X_OUTSIDE, MENU_Y, 2, 2);
            task->digimonMenuStep++;
        }
        break;
    }
    case MENU_STEP_SLIDE_OUT:
        if (Window_IsMoving(task->digimonMenuWindow) != 1) {
            answer = task->digimonMenuChoice;
        }
        break;
    }
    return answer;
}

/* 0x020E5A94 Closes the menu of a Digimon */
void PartnerFarm_CloseDigimonMenu(PartnerFarmTask *task)
{
    if (task->digimonMenuWindow != NO_WINDOW) {
        Window_Close(task->digimonMenuWindow);
        task->digimonMenuWindow = NO_WINDOW;
    }
    if (task->digimonMenuGraphic >= 0) {
        Graphic_Release(task->digimonMenuGraphic);
        task->digimonMenuGraphic = -1;
    }
}

/* 0x020E5AD0 The Digimon at a place (0 to 7) of the farm, or NULL */
DigimonData *PartnerFarm_GetMember(PartnerFarmTask *task, s32 place)
{
    SaveFarm *farm = task->farm;
    s32 i;
    s32 id;
    DigimonData *digimon;
    DigimonData *list;

    if (farm == NULL) {
        return NULL;
    }
    if (place < 0 || place >= FARM_MEMBER_PLACES) {
        return NULL;
    }
    list = task->digimon;
    id = farm->members[place];
    for (i = 0, digimon = list; i < MAX_DIGIMON; i++, digimon++) {
        if (id == digimon->id) {
            return &list[i];
        }
    }
    return NULL;
}

/* ---- functions: quest menu and way blocks ---- */

/* 0x020E5B38 The script command scene 4: opens the quest menu of overlay 0; its mode is the parameter of the scene */
void QuestMenu_StartByScript(void)
{
    QuestScreen_Open((s16)Script_GetSceneParameter());
}

/* 0x020E5B50 1 = the quest menu is closed, the script goes on */
s32 QuestMenu_IsOverForScript(void)
{
    return Menu_IsOpen(MENU_QUEST_SCREEN) == 0;
}

/* 0x020E5B6C The way blocks of a new game */
void WayBlocks_InitNewGame(void)
{
    s32 i = 0;
    s32 flag;

    /* the end is looked for only after the first flag, as in the ROM */
    do {
        flag = gNewGameWayBlocks[i];
        Flag_Set(flag);
        Flag_Set(flag + WAY_BLOCKS_KEPT);
        i++;
    } while (gNewGameWayBlocks[i] != WAY_BLOCKS_END);
}

/* 0x020E5BB0 A quest begins: the kept way blocks with the changes that its record lists */
void WayBlocks_SetForQuest(s32 questId)
{
    const s16 *flags = (const s16 *)Quest_Get(questId)->wayBlocks;    /* pairs of flag and on/off */
    s32 i;

    WayBlocks_Restore();
    if (flags == NULL || flags[0] == WAY_BLOCKS_END) {
        return;
    }
    i = 0;
    /* there is at least one pair, see above; the ROM looks for the end only behind it */
    do {
        if (flags[i + 1] == 0) {
            Flag_Clear(flags[i]);
        } else {
            Flag_Set(flags[i]);
        }
        i += 2;
    } while (flags[i] != WAY_BLOCKS_END);
}

/* 0x020E5C14 Back to the kept way blocks, when a quest is over */
void WayBlocks_Restore(void)
{
    s32 i;

    for (i = 0; i < WAY_BLOCK_COUNT; i++) {
        if (Flag_Test(i + FLAG_WAY_BLOCKS_KEPT) == 0) {
            Flag_Clear(i + FLAG_WAY_BLOCKS);
        } else {
            Flag_Set(i + FLAG_WAY_BLOCKS);
        }
    }
}

/* 0x020E5C54 A quest was done: what it has opened in the first group and closed in the second one stays so */
void WayBlocks_KeepOfQuest(void)
{
    s32 i;

    for (i = FLAG_WAY_BLOCKS; i < FLAG_WAY_BLOCKS + WAY_BLOCKS_OPENING; i++) {
        if (Flag_Test(i) == 0) {
            Flag_Clear(i + WAY_BLOCKS_KEPT);
        }
    }
    for (i = FLAG_WAY_BLOCKS_CLOSING; i < FLAG_WAY_BLOCKS_CLOSING + WAY_BLOCKS_CLOSING; i++) {
        if (Flag_Test(i) != 0) {
            Flag_Set(i + WAY_BLOCKS_KEPT);
        }
    }
}
