/* arm9 0x020D142C-0x020D2EE8, 25 functions. Tables at 0x0211C050 and 0x0212EB2C-0x0212EB50, variable at 0x021F8144.
 *   FarmPc_         the computer of the farms: opens the screens of overlay 6 one after the other
 *   ScreenPicture_  pictures behind a screen
 * and some helpers for texts, Digimon and farms. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/background_files.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* FarmPcTask.state. The highest digit is the group: main menu, choice of a farm, view of a farm */
enum {
    FARM_PC_START = 0,
    FARM_PC_GROUPS = 0x7000,        /* the bits of the group */

    MENU_OPEN = 0x1000,             /* main menu: "Change Farm Island settings", "Change out Digimon" */
    MENU_OPENED = 0x1001,
    MENU_CHOOSE = 0x1002,
    MENU_CLOSE = 0x1003,

    ISLANDS_OPEN = 0x2000,          /* which farm? */
    ISLANDS_FADE_IN = 0x2001,
    ISLANDS_CHOOSE = 0x2002,
    ISLANDS_FADE_OUT = 0x2003,
    ISLANDS_CLOSE = 0x2004,

    LIST_OPEN = 0x2005,             /* FarmPc_RunDigimonList */
    LIST_START = 0x2006,
    LIST_RUN = 0x2007,
    LIST_CLOSE = 0x2008,
    LIST_END = 0x2009,

    VIEW_OPEN = 0x3000,             /* the farm with its menu */
    VIEW_SHOW_FARM = 0x3001,
    VIEW_CHOOSE = 0x3002,
    VIEW_HIDE_INFO = 0x3003,        /* 0x3003 to 0x3007: nobody sets the first of them */
    VIEW_INFO_HIDDEN = 0x3004,
    VIEW_WAIT_KEY = 0x3005,
    VIEW_KEY_PRESSED = 0x3006,
    VIEW_SHOW_INFO = 0x3007,

    TALK_OPEN = 0x3008,             /* FarmPc_RunTalk */
    TALK_START = 0x3009,
    TALK_RUN = 0x300a,
    TALK_CLOSE = 0x300b,
    TALK_END = 0x300c,

    STATS_OPEN = 0x300d,            /* FarmPc_RunStats */
    STATS_OPEN_INFO = 0x300e,
    STATS_START = 0x300f,
    STATS_RUN = 0x3010,
    STATS_CLOSE = 0x3011,
    STATS_CLOSE_INFO = 0x3012,
    STATS_END = 0x3013,

    GOODS_OPEN = 0x3014,            /* FarmPc_RunGoods */
    GOODS_START = 0x3015,
    GOODS_RUN = 0x3016,
    GOODS_CLOSE = 0x3017,
    GOODS_END = 0x3018,

    BOARDS_OPEN = 0x3019,           /* FarmPc_RunBoards */
    BOARDS_START = 0x301a,
    BOARDS_RUN = 0x301b,
    BOARDS_CLOSE = 0x301c,
    BOARDS_END = 0x301d,

    TRAINING_OPEN = 0x301e,         /* FarmPc_RunTraining */
    TRAINING_START = 0x301f,
    TRAINING_RUN = 0x3020,
    TRAINING_CLOSE = 0x3021,
    TRAINING_END = 0x3022,

    VIEW_FADE_OUT = 0x3023,
    VIEW_CLOSE = 0x3024,
    FARM_PC_CLOSE = 0x3025
};

/* FarmPcTask.menuResult */
enum {
    MENU_CHOSEN = 1,
    MENU_CANCELLED = 2
};

/* FarmPcTask.menuChoice */
enum {
    MENU_ISLANDS = 0,
    MENU_DIGIMON = 1
};

/* FarmPcTask.viewChoice: column << 16 | row of the menu of the farm */
enum {
    CHOICE_ISLANDS = 0,             /* "Island select" */
    CHOICE_QUIT = 1,
    CHOICE_TALK = 0x10000,
    CHOICE_TRAINING = 0x10001,
    CHOICE_STATS = 0x20000,
    CHOICE_GOODS = 0x20001,
    CHOICE_TERRAIN_BOARD = 0x20002,
    CHOICE_BGM_BOARD = 0x20003,
    CHOICE_COLUMNS = 0xffff0000
};

/* FarmPcTask.islandResult */
enum {
    ISLANDS_WAITING = -1,
    ISLANDS_CHOSEN = 0,
    ISLANDS_CANCELLED = 1
};

enum {
    TASK_PRIORITY = 0x110,
    PICTURE_LAYER = 3,              /* the pictures behind stand on this layer of both screens */
    GRAPHIC_MENU = 0x80,
    GRAPHIC_VIEW = 0x95,
    NO_CYCLE = -1
};

/* gScreenPictureTiles: no picture on this layer */
#define NO_PICTURE 0xffff

/* ---- types ---- */

/* The task */
typedef struct FarmPcTask {
    u8 pad0[0x10];
    void (*destroy)(void);  /* 0x10: runs when the task ends */
    u8 pad14[8];
    s32 state;              /* 0x1c */
    s32 lastGroup;          /* 0x20: the group of the state before the present group; only FarmPc_SetState reads it */
    s32 menuChoice;         /* 0x24: MENU_ISLANDS, MENU_DIGIMON */
    s32 viewChoice;         /* 0x28: CHOICE_... */
    s32 farm;               /* 0x2c: place of the farm */
    s32 menuResult;         /* 0x30: MENU_CHOSEN, MENU_CANCELLED */
    s32 islandResult;       /* 0x34: ISLANDS_WAITING, ISLANDS_CHOSEN, ISLANDS_CANCELLED */
    s32 cycleMain;          /* 0x38: palette cycles of the pictures behind, NO_CYCLE */
    s32 cycleSub;           /* 0x3c */
} FarmPcTask;

/* Where a picture stands on the screen, in tiles */
typedef struct PicturePos {
    s8 x;
    s8 y;
} PicturePos;

/* ---- functions of this file ---- */

FarmPcTask *FarmPc_GetWork(void);
void FarmPc_SetState(FarmPcTask *task, u32 state);
void FarmPc_Init(FarmPcTask *task);
void FarmPc_End(void);
void FarmPc_Task(void);
void FarmPc_RunTalk(FarmPcTask *task);
void FarmPc_RunStats(FarmPcTask *task);
void FarmPc_RunGoods(FarmPcTask *task);
void FarmPc_RunBoards(FarmPcTask *task);
void FarmPc_RunTraining(FarmPcTask *task);
void FarmPc_RunDigimonList(FarmPcTask *task);
u16 ScreenPicture_Load(u32 main, s32 layer, s32 graphic, s32 palette, Box8 part, PicturePos pos);
s32 Digimon_GetSpeciesInList(DigimonData *digimonList, s32 id);

/* ---- tables and variable ---- */

/* 0x0211C050 a whole screen, in tiles */
const Box8 gFullScreenBox = { 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y };

/* 0x0212EB2C place of a Digimon that does not exist */
u16 gNoPlaceName[4] = { 0x6b, 0x68, 0x1a, LETTER_END };

/* 0x0212EB34 per screen (0 = main), per layer: the first tile of the picture that ScreenPicture_Load put there, NO_PICTURE */
u16 gScreenPictureTiles[2][4] = {
    { NO_PICTURE, NO_PICTURE, NO_PICTURE, NO_PICTURE },
    { NO_PICTURE, NO_PICTURE, NO_PICTURE, NO_PICTURE },
};

/* 0x0212EB44 music of the farm by its BGM board */
u8 gBgmBoardMusic[BGM_BOARD_COUNT] = { 36, 37, 41, 38, 42, 39, 43, 40, 44 };

/* 0x021F8144 the id of the task, 0 = none */
u32 gFarmPcTask;

/* ---- functions ---- */

/* 0x020D142C the task, 0 = the computer is off */
FarmPcTask *FarmPc_GetWork(void)
{
    if (gFarmPcTask != 0) {
        return Task_GetById(gFarmPcTask);
    }
    return 0;
}

/* 0x020D1450 sets the state and, when the group changes, keeps the group of the old one */
void FarmPc_SetState(FarmPcTask *task, u32 state)
{
    if (task->lastGroup != (state & FARM_PC_GROUPS)) {
        task->lastGroup = task->state & FARM_PC_GROUPS;
    }
    task->state = state;
}

/* 0x020D1470 turns the computer on; the caller waits for FarmPc_IsOver */
void FarmPc_Start(void)
{
    FarmPcTask *task = Task_Create(FarmPc_Task, TASK_PRIORITY);

    task->destroy = FarmPc_End;
    task->cycleMain = NO_CYCLE;
    task->cycleSub = NO_CYCLE;
    FarmPc_Init(task);
    gFarmPcTask = Task_GetId(task);
}

/* 0x020D14BC 1 when the computer is off again */
s32 FarmPc_IsOver(void)
{
    return gFarmPcTask == 0;
}

/* 0x020D14D8 clears both screens; the main screen is the upper one */
void FarmPc_Init(FarmPcTask *task)
{
    task->state = FARM_PC_START;
    task->lastGroup = 0;
    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(4);
    Screen_SetMode(5);
    reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;        /* the main screen above */
    Font_LoadMain(FONT_00, -1, 15);
    Font_LoadSub(FONT_00, -1, 15);
    task->menuChoice = MENU_ISLANDS;
    task->farm = 0;
}

/* 0x020D1548 runs when the task ends: takes the pictures and fonts away and clears both screens */
void FarmPc_End(void)
{
    FarmPcTask *task = Task_GetCurrent();

    if (task->cycleMain >= 0) {
        Screen_StopPaletteCycle(SCREEN_MAIN, task->cycleMain);
        task->cycleMain = NO_CYCLE;
    }
    ScreenPicture_Free(SCREEN_MAIN, PICTURE_LAYER);
    if (task->cycleSub >= 0) {
        Screen_StopPaletteCycle(SCREEN_SUB, task->cycleSub);
        task->cycleSub = NO_CYCLE;
    }
    ScreenPicture_Free(SCREEN_SUB, PICTURE_LAYER);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseSub(FONT_00);
    Screen_ClearMain();
    Screen_ClearSub();
    gFarmPcTask = 0;
}

/* 0x020D15D0 one frame; the states of the functions FarmPc_Run... are theirs */
void FarmPc_Task(void)
{
    FarmPcTask *task = FarmPc_GetWork();
    s32 selected;
    s32 farmCount;
    s32 answer;
    SaveFarm *farm;

    switch (task->state) {
    case FARM_PC_START:
        task->menuChoice = MENU_ISLANDS;
        FarmPc_SetState(task, MENU_OPEN);
        return;

    case MENU_OPEN:
        Window_SetLayersMain(0, 1);
        ScreenPicture_LoadFull(SCREEN_MAIN, PICTURE_LAYER, GRAPHIC_MENU, 0);
        if (task->cycleMain < 0) {
            task->cycleMain = Screen_StartPaletteCycle(SCREEN_MAIN, 0, 2, 15, 6);
        }
        Window_SetLayersSub(0, 1);
        ScreenPicture_LoadFull(SCREEN_SUB, PICTURE_LAYER, GRAPHIC_MENU, 0);
        if (task->cycleSub < 0) {
            task->cycleSub = Screen_StartPaletteCycle(SCREEN_SUB, 0, 2, 15, 6);
        }
        FarmPcMenu_Open(task->menuChoice);
        FarmPc_SetState(task, MENU_OPENED);
        return;

    case MENU_OPENED:
        FarmPc_SetState(task, MENU_CHOOSE);
        return;

    case MENU_CHOOSE:
        answer = FarmPcMenu_GetResult();
        task->menuResult = answer;
        if ((u32)(answer - MENU_CHOSEN) > MENU_CANCELLED - MENU_CHOSEN) {   /* neither of the two; the ROM has one comparison */
            return;
        }
        task->menuChoice = FarmPcMenu_GetChoice();
        FarmPcMenu_Close();
        FarmPc_SetState(task, MENU_CLOSE);
        return;

    case MENU_CLOSE:
        if (FarmPcMenu_IsClosed() == 0) {
            return;
        }
        if (task->menuResult == MENU_CANCELLED) {
            FarmPc_SetState(task, FARM_PC_CLOSE);
        } else if (task->menuResult == MENU_CHOSEN) {
            if (task->menuChoice == MENU_ISLANDS) {
                FarmPc_SetState(task, ISLANDS_OPEN);
            } else if (task->menuChoice == MENU_DIGIMON) {
                FarmPc_SetState(task, LIST_OPEN);
            }
        }
        return;

    case LIST_OPEN:
    case LIST_START:
    case LIST_RUN:
    case LIST_CLOSE:
    case LIST_END:
        FarmPc_RunDigimonList(task);
        return;

    case ISLANDS_OPEN:
        Screen_SetMode(5);
        ScreenPicture_LoadFull(SCREEN_MAIN, PICTURE_LAYER, GRAPHIC_MENU, 0);
        if (task->cycleMain < 0) {
            task->cycleMain = Screen_StartPaletteCycle(SCREEN_MAIN, 0, 2, 15, 6);
        }
        FarmStats_Open(FARM_STATS_MAIN | FARM_STATS_CHOOSE_FARM, 1, 0);
        Window_SetLayersSub(0, 1);
        ScreenPicture_LoadFull(SCREEN_SUB, PICTURE_LAYER, GRAPHIC_MENU, 0);
        if (task->cycleSub < 0) {
            task->cycleSub = Screen_StartPaletteCycle(SCREEN_SUB, 0, 2, 15, 6);
        }
        FarmInfo_Open(FARM_INFO_BACK | FARM_INFO_OK | FARM_INFO_OTHER_FARMS, 0);
        FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        FarmInfo_SetActive(FARM_INFO_PAUSED);
        task->islandResult = ISLANDS_WAITING;
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        FarmPc_SetState(task, ISLANDS_FADE_IN);
        return;

    case ISLANDS_FADE_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        FarmInfo_SetActive(FARM_INFO_ACTIVE);
        FarmPc_SetState(task, ISLANDS_CHOOSE);
        /* fall through */

    case ISLANDS_CHOOSE:
        farmCount = Farm_Count();
        selected = FarmInfo_GetTab();
        FarmStats_Set(selected, Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        FarmInfo_SetPage(task->farm + 1, farmCount);
        answer = FarmInfo_GetInput();
        if (answer == FARM_INFO_PREVIOUS_FARM) {
            if (farmCount > 1) {
                task->farm = (task->farm + farmCount - 1) % farmCount;
            }
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (answer == FARM_INFO_NEXT_FARM) {
            if (farmCount > 1) {
                task->farm = (task->farm + farmCount + 1) % farmCount;
            }
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (answer == FARM_INFO_CONFIRMED) {
            task->islandResult = ISLANDS_CHOSEN;
            Sound_PlayEffect(SOUND_CONFIRM);
        } else if (answer == FARM_INFO_CANCELLED) {
            task->islandResult = ISLANDS_CANCELLED;
            Sound_PlayEffect(SOUND_CANCEL);
        }
        if (task->islandResult < 0) {
            return;
        }
        FarmInfo_SetActive(FARM_INFO_PAUSED);
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        FarmPc_SetState(task, ISLANDS_FADE_OUT);
        return;

    case ISLANDS_FADE_OUT:
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        FarmStats_Close(1, 0);
        FarmInfo_Close();
        FarmPc_SetState(task, ISLANDS_CLOSE);
        return;

    case ISLANDS_CLOSE:
        if (FarmStats_IsClosed() == 0) {
            return;
        }
        if (task->cycleMain >= 0) {
            Screen_StopPaletteCycle(SCREEN_MAIN, task->cycleMain);
            task->cycleMain = NO_CYCLE;
        }
        ScreenPicture_Free(SCREEN_MAIN, PICTURE_LAYER);
        if (task->cycleSub >= 0) {
            Screen_StopPaletteCycle(SCREEN_SUB, task->cycleSub);
            task->cycleSub = NO_CYCLE;
        }
        ScreenPicture_Free(SCREEN_SUB, PICTURE_LAYER);
        if (task->islandResult == ISLANDS_CANCELLED) {
            FarmPc_SetState(task, MENU_OPEN);
        } else {
            FarmPc_SetState(task, VIEW_OPEN);
        }
        return;

    case VIEW_OPEN:
        Window_SetLayersMain(0, 1);
        ScreenPicture_LoadFull(SCREEN_MAIN, PICTURE_LAYER, GRAPHIC_VIEW, 0);
        FarmInfo_Open(FARM_INFO_MAIN, 1);
        FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        Sound_PlayMusic(BgmBoard_GetMusic(Farm_GetBgmBoard(Farm_Get(task->farm))));
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        FarmPc_SetState(task, VIEW_SHOW_FARM);
        return;

    case VIEW_SHOW_FARM:
        FarmMap_Open(Farm_GetTerrain(Farm_Get(task->farm)), FARM_MAP_SUB, 0);
        farm = Farm_Get(task->farm);
        FarmMap_ShowGoods(farm->goods, gSaveData.farmGoods);
        farm = Farm_Get(task->farm);
        FarmMap_ShowMembers(farm->members, gSaveData.digimon, FARM_MAP_SHUFFLED);
        FarmMap_StartTour();
        task->viewChoice = CHOICE_ISLANDS;
        FarmMenu_Open(0);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        FarmPc_SetState(task, VIEW_CHOOSE);
        return;

    case VIEW_CHOOSE:
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        if (FarmMenu_IsClosed() == 0) {
            return;
        }
        answer = FarmMenu_GetChoice();
        task->viewChoice = answer;
        selected = answer & CHOICE_COLUMNS;
        if (selected == CHOICE_ISLANDS) {       /* the column with "Island select" and the way out */
            Screen_FadeOut(SCREEN_MAIN, 0, 4);
            Screen_FadeOut(SCREEN_SUB, 0, 4);
            FarmPc_SetState(task, VIEW_FADE_OUT);
        } else if (selected == CHOICE_TALK) {
            if (answer == CHOICE_TALK) {
                FarmPc_SetState(task, TALK_OPEN);
            } else if (answer == CHOICE_TRAINING) {
                FarmPc_SetState(task, TRAINING_OPEN);
            }
        } else if (selected == CHOICE_STATS) {
            if (answer == CHOICE_STATS) {
                FarmPc_SetState(task, STATS_OPEN);
            } else if (answer == CHOICE_GOODS) {
                FarmPc_SetState(task, GOODS_OPEN);
            } else if (answer == CHOICE_TERRAIN_BOARD) {
                FarmPc_SetState(task, BOARDS_OPEN);
            } else if (answer == CHOICE_BGM_BOARD) {
                FarmPc_SetState(task, BOARDS_OPEN);
            }
        }
        return;

    case VIEW_HIDE_INFO:
        FarmInfo_Close();
        FarmPc_SetState(task, VIEW_INFO_HIDDEN);
        return;

    case VIEW_INFO_HIDDEN:
        FarmPc_SetState(task, VIEW_WAIT_KEY);
        return;

    case VIEW_WAIT_KEY:
        if ((Keys_Pressed() & KEY_B) == 0) {
            return;
        }
        FarmPc_SetState(task, VIEW_KEY_PRESSED);
        return;

    case VIEW_KEY_PRESSED:
        FarmPc_SetState(task, VIEW_SHOW_INFO);
        return;

    case VIEW_SHOW_INFO:
        FarmInfo_Open(FARM_INFO_MAIN, 1);
        FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        FarmMenu_Open(task->viewChoice);
        FarmPc_SetState(task, VIEW_CHOOSE);
        return;

    case TALK_OPEN:
    case TALK_START:
    case TALK_RUN:
    case TALK_CLOSE:
    case TALK_END:
        FarmPc_RunTalk(task);
        return;

    case STATS_OPEN:
    case STATS_OPEN_INFO:
    case STATS_START:
    case STATS_RUN:
    case STATS_CLOSE:
    case STATS_CLOSE_INFO:
    case STATS_END:
        FarmPc_RunStats(task);
        return;

    case GOODS_OPEN:
    case GOODS_START:
    case GOODS_RUN:
    case GOODS_CLOSE:
    case GOODS_END:
        FarmPc_RunGoods(task);
        return;

    case BOARDS_OPEN:
    case BOARDS_START:
    case BOARDS_RUN:
    case BOARDS_CLOSE:
    case BOARDS_END:
        FarmPc_RunBoards(task);
        return;

    case TRAINING_OPEN:
    case TRAINING_START:
    case TRAINING_RUN:
    case TRAINING_CLOSE:
    case TRAINING_END:
        FarmPc_RunTraining(task);
        return;

    case VIEW_FADE_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Sound_PlayMusic(MUSIC_MENU);
        FarmInfo_Close();
        FarmMap_HideGoods();
        FarmMap_HideMembers();
        FarmMap_Close();
        FarmPc_SetState(task, VIEW_CLOSE);
        return;

    case VIEW_CLOSE:
        if (FarmMap_IsClosed() == 0) {
            return;
        }
        Screen_SetMode(5);
        if (task->viewChoice == CHOICE_ISLANDS) {
            FarmPc_SetState(task, ISLANDS_OPEN);
        } else if (task->viewChoice == CHOICE_QUIT) {
            FarmPc_SetState(task, FARM_PC_CLOSE);
        }
        return;

    case FARM_PC_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Sound_StopMusic();
        if (task->cycleMain >= 0) {
            Screen_StopPaletteCycle(SCREEN_MAIN, task->cycleMain);
            task->cycleMain = NO_CYCLE;
        }
        ScreenPicture_Free(SCREEN_MAIN, PICTURE_LAYER);
        if (task->cycleSub >= 0) {
            Screen_StopPaletteCycle(SCREEN_SUB, task->cycleSub);
            task->cycleSub = NO_CYCLE;
        }
        ScreenPicture_Free(SCREEN_SUB, PICTURE_LAYER);
        Task_EndById(gFarmPcTask);
        return;
    }
}

/* 0x020D2184 "Talk": talking to the Digimon of the farm */
void FarmPc_RunTalk(FarmPcTask *task)
{
    switch (task->state) {
    case TALK_OPEN:
        FarmInfo_Close();
        Font_ReleaseSub(FONT_00);
        FarmPc_SetState(task, TALK_START);
        return;

    case TALK_START:
        if (FarmInfo_IsClosed() != 0) {
            FarmTalk_Open(&gSaveData.farms[task->farm], gSaveData.digimon);
            FarmPc_SetState(task, TALK_RUN);
        }
        return;

    case TALK_RUN:
        if (FarmTalk_IsClosed() != 0) {
            FarmPc_SetState(task, TALK_CLOSE);
        }
        return;

    case TALK_CLOSE:
        FarmPc_SetState(task, TALK_END);
        return;

    case TALK_END:
        Font_LoadSub(FONT_00, -1, 15);
        FarmInfo_Open(FARM_INFO_MAIN, 1);
        FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        Window_SetLayersSub(0, 1);
        FarmMenu_Open(task->viewChoice);
        FarmMap_StartTour();
        FarmPc_SetState(task, VIEW_CHOOSE);
        break;
    }
}

/* 0x020D22AC "Farm Stats" */
void FarmPc_RunStats(FarmPcTask *task)
{
    s32 selected;

    switch (task->state) {
    case STATS_OPEN:
        FarmInfo_Close();
        FarmPc_SetState(task, STATS_OPEN_INFO);
        return;

    case STATS_OPEN_INFO:
        if (FarmInfo_IsClosed() != 0) {
            Window_SetLayersSub(0, 1);
            FarmInfo_Open(FARM_INFO_BACK | FARM_INFO_TABS, 3);
            FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
            FarmPc_SetState(task, STATS_START);
        }
        return;

    case STATS_START:
        FarmStats_Open(FARM_STATS_MAIN, 1, 0);
        FarmStats_Set(FARM_PAGE_DIGIMON, Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        FarmPc_SetState(task, STATS_RUN);
        return;

    case STATS_RUN:
        if (Input_IsHeld(INPUT_PEN | INPUT_DIRECTIONS) == 0) {
            selected = FarmInfo_GetTab();
            FarmStats_Set(selected, Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        }
        if (FarmInfo_GetInput() == FARM_INFO_CANCELLED) {
            Sound_PlayEffect(SOUND_CANCEL);
            FarmPc_SetState(task, STATS_CLOSE);
        }
        return;

    case STATS_CLOSE:
        FarmStats_Close(1, 0);
        FarmPc_SetState(task, STATS_CLOSE_INFO);
        return;

    case STATS_CLOSE_INFO:
        FarmInfo_Close();
        FarmPc_SetState(task, STATS_END);
        return;

    case STATS_END:
        if (FarmStats_IsClosed() != 0 && FarmInfo_IsClosed() != 0) {
            FarmInfo_Open(FARM_INFO_MAIN, 1);
            FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
            Window_SetLayersSub(0, 1);
            FarmMenu_Open(task->viewChoice);
            FarmPc_SetState(task, VIEW_CHOOSE);
        }
        return;
    }
}

/* 0x020D2488 "Set of Goods": which goods stand on the farm. With the debug button held no farm is handed over. */
void FarmPc_RunGoods(FarmPcTask *task)
{
    switch (task->state) {
    case GOODS_OPEN:
        FarmInfo_Close();
        FarmPc_SetState(task, GOODS_START);
        break;

    case GOODS_START:
        if (FarmInfo_IsClosed() != 0) {
            if (Keys_Held() & KEY_DEBUG) {
                FarmGoodsScreen_Open(0);
            } else {
                FarmGoodsScreen_Open(Farm_Get(task->farm));
            }
            FarmPc_SetState(task, GOODS_RUN);
        }
        break;

    case GOODS_RUN:
        if (FarmGoodsScreen_IsClosed() == 1) {
            FarmPc_SetState(task, GOODS_CLOSE);
        }
        break;

    case GOODS_CLOSE:
        FarmPc_SetState(task, GOODS_END);
        break;

    case GOODS_END:
        FarmInfo_Open(FARM_INFO_MAIN, 1);
        FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        Window_SetLayersSub(0, 1);
        FarmMenu_Open(task->viewChoice);
        FarmPc_SetState(task, VIEW_CHOOSE);
        break;
    }
}

/* 0x020D259C the terrain boards or the BGM boards of the farm */
void FarmPc_RunBoards(FarmPcTask *task)
{
    s32 boards;

    switch (task->state) {
    case BOARDS_OPEN:
        FarmInfo_Close();
        FarmPc_SetState(task, BOARDS_START);
        break;

    case BOARDS_START:
        if (FarmInfo_IsClosed() != 0) {
            if (task->viewChoice != CHOICE_TERRAIN_BOARD) {
                boards = BOARDS_BGM;
            } else {
                boards = BOARDS_TERRAIN;
            }
            BoardScreen_Open(Farm_Get(task->farm), boards);
            FarmPc_SetState(task, BOARDS_RUN);
        }
        break;

    case BOARDS_RUN:
        if (BoardScreen_IsClosed() == 1) {
            FarmPc_SetState(task, BOARDS_CLOSE);
        }
        break;

    case BOARDS_CLOSE:
        FarmPc_SetState(task, BOARDS_END);
        break;

    case BOARDS_END:
        FarmInfo_Open(FARM_INFO_MAIN, 1);
        FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        Window_SetLayersSub(0, 1);
        FarmMenu_Open(task->viewChoice);
        FarmPc_SetState(task, VIEW_CHOOSE);
        break;
    }
}

/* 0x020D26B4 "Training" with the training pens of the farm's goods */
void FarmPc_RunTraining(FarmPcTask *task)
{
    switch (task->state) {
    case TRAINING_OPEN:
        FarmInfo_Close();
        FarmPc_SetState(task, TRAINING_START);
        return;

    case TRAINING_START:
        if (FarmInfo_IsClosed() != 0) {
            TrainingScreen_Open(Farm_Get(task->farm));
            FarmPc_SetState(task, TRAINING_RUN);
        }
        return;

    case TRAINING_RUN:
        if (TrainingScreen_IsClosed() != 0) {
            FarmPc_SetState(task, TRAINING_CLOSE);
        }
        return;

    case TRAINING_CLOSE:
        FarmPc_SetState(task, TRAINING_END);
        return;

    case TRAINING_END:
        FarmInfo_Open(FARM_INFO_MAIN, 1);
        FarmInfo_Set(Farm_Get(task->farm), gSaveData.digimon, gSaveData.farmGoods);
        Window_SetLayersSub(0, 1);
        FarmMenu_Open(task->viewChoice);
        FarmPc_SetState(task, VIEW_CHOOSE);
        return;
    }
}

/* 0x020D27B0 the lists of all Digimon, in which they are put on the farms and taken off */
void FarmPc_RunDigimonList(FarmPcTask *task)
{
    switch (task->state) {
    case LIST_OPEN:
        Font_ReleaseMain(FONT_00);
        Font_ReleaseSub(FONT_00);
        if (task->cycleMain >= 0) {
            Screen_StopPaletteCycle(SCREEN_MAIN, task->cycleMain);
            task->cycleMain = NO_CYCLE;
        }
        ScreenPicture_Free(SCREEN_MAIN, PICTURE_LAYER);
        if (task->cycleSub >= 0) {
            Screen_StopPaletteCycle(SCREEN_SUB, task->cycleSub);
            task->cycleSub = NO_CYCLE;
        }
        ScreenPicture_Free(SCREEN_SUB, PICTURE_LAYER);
        FarmPc_SetState(task, LIST_START);
        return;

    case LIST_START:
        MoveDigimon_Open(gSaveData.digimon, gSaveData.farms, gSaveData.farmGoods, 0);
        FarmPc_SetState(task, LIST_RUN);
        return;

    case LIST_RUN:
        if (MoveDigimon_IsClosed() != 0) {
            FarmPc_SetState(task, LIST_CLOSE);
        }
        return;

    case LIST_CLOSE:
        Font_LoadMain(FONT_00, -1, 15);
        Font_LoadSub(FONT_00, -1, 15);
        FarmPc_SetState(task, LIST_END);
        return;

    case LIST_END:
        FarmPc_SetState(task, MENU_OPEN);
        return;
    }
}

/* 0x020D28EC shows a picture that fills a layer. main: SCREEN_MAIN or SCREEN_SUB */
void ScreenPicture_LoadFull(s32 main, s32 layer, s32 graphic, s32 palette)
{
    PicturePos pos = { 0, 0 };

    ScreenPicture_Load(main, layer, graphic, palette, gFullScreenBox, pos);
}

/* 0x020D2948 shows a part of a picture on a layer, in place of the one from before; its first tile. part, pos: in tiles */
u16 ScreenPicture_Load(u32 main, s32 layer, s32 graphic, s32 palette, Box8 part, PicturePos pos)
{
    BgGraphics graphics;
    u32 screen = (main & 1) == 0;   /* row of gScreenPictureTiles */

    if (gScreenPictureTiles[screen][layer] != NO_PICTURE) {
        ScreenPicture_Free(main, layer);
    }
    Background_LoadForFrame(graphic, &graphics);
    if ((main & 1) != 0) {
        gScreenPictureTiles[0][layer] = Background_ShowMain(&graphics, layer, 0xffff, palette, pos.x, pos.y, part.w, part.h,
                                                            part.x, part.y);
    } else {
        gScreenPictureTiles[1][layer] = Background_ShowSub(&graphics, layer, 0xffff, palette, pos.x, pos.y, part.w, part.h,
                                                           part.x, part.y);
    }
    return gScreenPictureTiles[screen][layer];
}

/* 0x020D2A70 takes the picture of a layer away and clears the layer */
void ScreenPicture_Free(u32 main, s32 layer)
{
    u32 screen = (main & 1) == 0;

    if (gScreenPictureTiles[screen][layer] == NO_PICTURE) {
        return;
    }
    if ((main & 1) != 0) {
        Video_FreeTilesMain(layer, gScreenPictureTiles[0][layer]);
        gScreenPictureTiles[0][layer] = NO_PICTURE;
        Background_FillMain((u8)layer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    } else {
        Video_FreeTilesSub(layer, gScreenPictureTiles[1][layer]);
        gScreenPictureTiles[1][layer] = NO_PICTURE;
        Background_FillSub((u8)layer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    }
}

/* 0x020D2B48 writes system texts one below the other. textIds: count numbers (u16); flags: DRAW_...; box: place and size of the first
 * line in tiles; tile: first tile of the video memory to use. Returns the first tile behind them */
s32 Text_DrawSystemLines(void *textIds, s32 count, s32 flags, Box8 box, s32 tile)
{
    u16 *ids = textIds;
    s32 i;

    for (i = 0; i < count; i++) {
        Text_DrawLine(box.x, box.y, Text_GetSystemText(ids[i]), FONT_00, tile, flags, box.w);
        box.y += box.h;
        tile += box.h * box.w;
    }
    return tile;
}

/* 0x020D2BE8 the same into a window */
s32 Window_DrawSystemLines(u8 window, void *textIds, s32 count, s32 flags, Box8 box, s32 tile)
{
    u16 *ids = textIds;
    s32 i;

    for (i = 0; i < count; i++) {
        Window_DrawText(window, box.x, box.y, box.w, box.h, Text_GetSystemText(ids[i]), (u16)tile, FONT_00, flags);
        box.y += box.h;
        tile += box.w * box.h;
    }
    return tile;
}

/* 0x020D2C94 writes a text into a box; the first tile behind it */
s32 Text_DrawInBox(void *text, s32 flags, Box8 box, s32 tile)
{
    Text_DrawLine(box.x, box.y, text, FONT_00, tile, flags, box.w);
    return box.h * box.w + tile;
}

/* 0x020D2CE8 the same into a window, with any FONT_... */
s32 Window_DrawTextInBox(u8 window, void *text, s32 flags, Box8 box, s32 font, s32 tile)
{
    Window_DrawText(window, box.x, box.y, box.w, box.h, text, (u16)tile, font, flags);
    return box.h * box.w + tile;
}

/* 0x020D2D58 the kind of character that shows a Digimon of a list on a map, 0xffff = it is not there */
s32 Digimon_GetCharacterInList(void *digimonList, s32 id)
{
    s32 species = Digimon_GetSpeciesInList(digimonList, id);

    if (species != -1) {
        return Species_GetCharacter(species);
    }
    return 0xffff;
}

/* 0x020D2D78 species of a Digimon by its id in a list of MAX_DIGIMON records (DigimonData), -1 = not there */
s32 Digimon_GetSpeciesInList(DigimonData *digimonList, s32 id)
{
    s32 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        if (id == digimonList[i].id) {
            return digimonList[i].species;
        }
    }
    return -1;
}

/* 0x020D2DB4 number for Sound_PlayMusic */
u8 BgmBoard_GetMusic(s32 board)
{
    if (board < 0 || board >= BGM_BOARD_COUNT) {
        board = 0;
    }
    return gBgmBoardMusic[board];
}

/* 0x020D2DD8 the trainings that the goods of a farm bring, each one once: writes a number for each of the places for goods
 * (TRAINING_KINDS = none), returns how many trainings there are */
s32 Farm_CollectTrainings(void *saveFarm, s32 *trainings)
{
    SaveFarm *farm = saveFarm;
    SaveItem *goods;
    s32 count;
    s32 i;
    s32 j;
    s32 training;

    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        trainings[i] = TRAINING_KINDS;
    }
    count = 0;
    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        if (farm->goods[i] != 0) {
            goods = Goods_Find(gSaveData.farmGoods, farm->goods[i]);
            training = Goods_GetTraining(goods->kind);
            if (training != NO_TRAINING) {
                for (j = 0; j < count; j++) {
                    if (training == trainings[j]) {
                        break;
                    }
                }
                if (j == count) {
                    trainings[count] = training;
                    count++;
                }
            }
        }
    }
    return count;
}

/* 0x020D2E7C where a Digimon is: "Party", the name of its farm or "DigiBank" */
u16 *Digimon_GetPlaceName(void *digimonData)
{
    DigimonData *digimon = digimonData;
    s32 farm;

    if (digimon == 0) {
        return gNoPlaceName;
    }
    if (Party_Find(digimon->id) != -1) {
        return Text_GetSystemText(TEXT_PARTY);
    }
    farm = Farm_FindIndexByMember(digimon->id, gSaveData.farms);
    if (farm >= 0) {
        return Farm_GetName(&gSaveData.farms[farm]);
    }
    return Text_GetSystemText(TEXT_BANK);
}
