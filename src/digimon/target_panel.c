/* arm9 0x020EDB48-0x020EE560, 19 functions.
 *   TargetPanel   the panel "Where do you want to move?" on the main screen: a Digimon, its place and the place that the list on
 *                 the other screen shows (move_digimon.c opens it, the list in digimon_list.c tells it the place)
 *   Lid           the game stands still while the lid is closed
 *   Game          the interrupt function of the vertical blank */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* TargetPanelTask.icons */
enum {
    ICON_STAGE = 0,             /* or the state: quest client, guest, away */
    ICON_FAMILY = 1,
    ICON_LEVEL = 2,             /* "LV" */
    ICON_ARROWS = 3,            /* three sprites in a row between the two places */
    ICON_ARROW_COUNT = 3,
    ICON_COUNT = 6
};

/* TargetPanelTask.placePictures */
enum {
    PICTURE_NOW = 0,
    PICTURE_TARGET = 1,
    PICTURE_COUNT = 2
};

enum {
    NO_ICON = -1,
    NO_CHARACTER = 0xffff,      /* Digimon_GetCharacterInList */
    NO_FARM = -1,

    GRAPHIC_PANEL = 0x97,
    IMAGE_ARROW = 0x168,

    TEXT_WHERE_TO = 0x164,      /* number of gSystemTexts: "Where do you want to move?" */

    LID_WAIT_FRAMES = 8,

    /* The word of the SDK that OS_WaitVBlankIntr waits for (OS_IRQ_CHECK): distance from the start of the DTCM */
    DTCM_IRQ_CHECK_PAGE = 0x3000,
    DTCM_IRQ_CHECK = 0xff8
};

/* ---- types ---- */

/* the task of the panel */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    DigimonData *digimon;       /* 0x1c */
    s32 unread20;               /* 0x20: set to 0 and never read */
    s32 character;              /* 0x24: slot of the character that shows the Digimon, -1 = none */
    s8 icons[ICON_COUNT];       /* 0x28: sprites of digimonWindow, NO_ICON = none */
    u8 pad2e[2];
    s8 graphic;                 /* 0x30: slot of the frame graphic */
    u8 titleWindow;             /* 0x31 */
    u8 digimonWindow;           /* 0x32 */
    u8 placeWindow;             /* 0x33 */
    s8 placePictures[PICTURE_COUNT];    /* 0x34: sprites of placeWindow with the terrains of the farms */
    s32 target;                 /* 0x38: the place shown, a page of the list (DIGIMON_LIST_...), -1 = none yet */
} TargetPanelTask;

/* the task of the closed lid */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s16 wait;                   /* 0x1c: frames before it looks at the lid */
} LidTask;

/* ---- the functions of this file ---- */

void *TargetPanel_GetTask(void);
void TargetPanel_Init(TargetPanelTask *task);
void TargetPanel_OnEnd(void);
void TargetPanel_Task(void);
void TargetPanel_OpenTitle(TargetPanelTask *task);
void TargetPanel_OpenDigimon(TargetPanelTask *task);
void TargetPanel_OpenPlaces(TargetPanelTask *task);
void TargetPanel_CloseTitle(TargetPanelTask *task);
void TargetPanel_CloseDigimon(TargetPanelTask *task);
void TargetPanel_ClosePlaces(TargetPanelTask *task);
void Lid_Task(void);
void Lid_Resume(void);

/* ---- variables ---- */

extern u8 SDK_AUTOLOAD_DTCM_START[];    /* start of the DTCM, from the linker script */

/* 0x021FA8EC number of the panel's task, 0 = closed */
u32 gTargetPanelTask;

/* ---- functions ---- */

/* 0x020EDB48 the task of the panel, 0 = closed */
void *TargetPanel_GetTask(void)
{
    u32 id = gTargetPanelTask;

    if (id != 0) {
        return Task_GetById(id);
    }
    return 0;
}

/* 0x020EDB6C opens the panel for a Digimon that shall go to another place */
void TargetPanel_Open(void *digimon)
{
    TargetPanelTask *task = Task_Create(TargetPanel_Task, 0x110);
    s32 i;

    task->onEnd = TargetPanel_OnEnd;
    task->digimon = digimon;
    task->graphic = -1;
    task->titleWindow = NO_WINDOW;
    task->digimonWindow = NO_WINDOW;
    task->placeWindow = NO_WINDOW;
    task->character = -1;
    for (i = 0; i < ICON_COUNT; i++) {
        task->icons[i] = NO_ICON;
    }
    for (i = 0; i < PICTURE_COUNT; i++) {
        task->placePictures[i] = NO_ICON;
    }
    TargetPanel_Init(task);
    gTargetPanelTask = Task_GetId(task);
}

/* 0x020EDC08 closes the panel, if it is open */
void TargetPanel_Close(void)
{
    if (gTargetPanelTask != 0) {
        Task_EndById(gTargetPanelTask);
    }
}

/* 0x020EDC28 is the panel closed? */
s32 TargetPanel_IsClosed(void)
{
    return gTargetPanelTask == 0;
}

/* 0x020EDC44 is the panel open? */
s32 TargetPanel_IsOpen(void)
{
    s32 isClosed = TargetPanel_IsClosed();

    return isClosed == 0;
}

/* 0x020EDC5C writes the name of the place that the Digimon would go to; for a farm with the picture of its terrain.
 * page: DIGIMON_LIST_... */
void TargetPanel_ShowTarget(s32 page)
{
    u16 *text;
    s32 farm;
    TargetPanelTask *task;

    text = 0;
    farm = NO_FARM;
    task = TargetPanel_GetTask();
    if (task->target == page) {
        return;
    }
    Window_FillText(task->placeWindow, 21, 7, 9, 2, WINDOW_FILL);
    if (task->placePictures[PICTURE_TARGET] >= 0) {
        Window_DeleteSprite(task->placeWindow, task->placePictures[PICTURE_TARGET]);
        task->placePictures[PICTURE_TARGET] = NO_ICON;
    }
    switch (page) {
    case DIGIMON_LIST_ALL:
        break;
    case DIGIMON_LIST_PARTY:
        text = Text_GetSystemText(TEXT_PARTY);
        farm = NO_FARM;
        break;
    case DIGIMON_LIST_FARM:
        text = Farm_GetName(&gSaveData.farms[0]);
        farm = 0;
        break;
    case DIGIMON_LIST_FARM + 1:
        text = Farm_GetName(&gSaveData.farms[1]);
        farm = 1;
        break;
    case DIGIMON_LIST_FARM + 2:
        text = Farm_GetName(&gSaveData.farms[2]);
        farm = 2;
        break;
    case DIGIMON_LIST_FARM + 3:
        text = Farm_GetName(&gSaveData.farms[3]);
        farm = 3;
        break;
    case DIGIMON_LIST_BANK:
        text = Text_GetSystemText(TEXT_BANK);
        farm = NO_FARM;
        break;
    }
    if (text != 0) {
        Window_DrawText(task->placeWindow, 21, 0, 9, 2, text, 18, FONT_00, DRAW_WHITE | DRAW_CENTERED);
        if (farm >= 0 && farm <= SAVE_FARM_COUNT - 1) {
            task->placePictures[PICTURE_TARGET] =
                Window_AddSprite(Terrain_GetPicture(Farm_GetTerrain(&gSaveData.farms[farm])), 172, 76, 2, 0, 0, 1, 0,
                                 task->placeWindow, -1);
        }
    }
    task->target = page;
}

/* 0x020EDE20 opens the three windows */
void TargetPanel_Init(TargetPanelTask *task)
{
    task->unread20 = 0;
    TargetPanel_OpenTitle(task);
    TargetPanel_OpenDigimon(task);
    TargetPanel_OpenPlaces(task);
}

/* 0x020EDE48 end function of the task */
void TargetPanel_OnEnd(void)
{
    TargetPanelTask *task = Task_GetCurrent();

    TargetPanel_ClosePlaces(task);
    TargetPanel_CloseDigimon(task);
    TargetPanel_CloseTitle(task);
    gTargetPanelTask = 0;
}

/* 0x020EDE7C run function of the task: nothing to do, the list calls TargetPanel_ShowTarget */
void TargetPanel_Task(void)
{
    Task_GetCurrent();
}

/* 0x020EDE88 the window that fills the screen, with the question at the top */
void TargetPanel_OpenTitle(TargetPanelTask *task)
{
    WindowDesc desc;

    task->graphic = WindowGraphic_LoadMain(GRAPHIC_PANEL, NEW_TILES, 1);
    desc.flags = 0;
    desc.x = 0;
    desc.y = 0;
    desc.graphic = task->graphic;
    desc.graphicX = 32;
    desc.graphicY = 24;
    desc.width = SCREEN_TILES_X;
    desc.height = SCREEN_TILES_Y;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 44;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->titleWindow = Window_Open(&desc);
    Window_DrawText(task->titleWindow, 2, 2, 22, 2, Text_GetSystemText(TEXT_WHERE_TO), 0, FONT_00, DRAW_WHITE);
}

/* 0x020EDF48 the Digimon: its character, name, level and icons. A quest's client, a guest or one that is away has an icon for
 * that and no level. */
void TargetPanel_OpenDigimon(TargetPanelTask *task)
{
    WindowDesc desc;
    u16 levelText[4];
    u16 *out;
    s32 kind;
    s32 stateAnim;
    s32 i;

    desc.flags = WINDOW_NO_FRAME;
    desc.x = 9;
    desc.y = 17;
    desc.graphic = 0;
    desc.graphicX = 9;
    desc.graphicY = 17;
    desc.width = 16;
    desc.height = 2;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 32;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->digimonWindow = Window_Open(&desc);
    if (task->digimon == 0) {
        return;
    }

    kind = Digimon_GetCharacterInList(gSaveData.digimon, task->digimon->id);
    if (kind != NO_CHARACTER) {
        s32 character = Character_CreateMain(kind, 128, 132, 0);

        task->character = character;
        Character_SetMapPriorityMain(character, 1);
        Character_SetPose(Character_GetMain(task->character), POSE_DOWN_RIGHT);
    }

    out = levelText;                    /* already here: the ROM keeps the address from this place on */
    stateAnim = Digimon_GetStateIconAnim(task->digimon);
    Window_DrawText(task->digimonWindow, 0, 0, 8, 2, Digimon_GetNameOrNone(task->digimon), 0, FONT_DG, DRAW_WHITE);
    task->icons[ICON_STAGE] =
        Window_AddSprite(IMAGE_FAMILY_ICON, 144, 152, 0, 0, 0, 1,
                         Stage_GetIconAnim(task->digimon->stage, task->digimon), task->digimonWindow, -1);
    if (stateAnim != -1) {
        Window_SetSpritePosition(task->digimonWindow, task->icons[ICON_STAGE], 140, 152);
        Window_SetSpriteAnim(task->digimonWindow, task->icons[ICON_STAGE], stateAnim);
    }
    task->icons[ICON_FAMILY] = Window_AddSprite(IMAGE_FAMILY_ICON, 144, 152, 0, 0, 1, 1,
                                                Family_GetIconAnim(task->digimon->family), task->digimonWindow, -1);
    task->icons[ICON_LEVEL] = Window_AddSprite(IMAGE_LEVEL, 144, 152, 0, 0, 0, 1, 0, task->digimonWindow, -1);
    if (stateAnim == -1) {
        u16 *end = Text_FromNumber(task->digimon->level, 2, out, 0);

        *end = LETTER_END;
        Window_DrawText(task->digimonWindow, 12, 1, 2, 1, levelText, 22, FONT_S2, DRAW_FIXED_WIDTH);
    }
    for (i = 0; i < ICON_ARROW_COUNT; i++) {
        task->icons[ICON_ARROWS + i] =
            Window_AddSprite(IMAGE_ARROW, (s16)(96 + i * 24), 96, 1, 0, 0x41, 1, 5, task->digimonWindow, -1);
    }
}

/* 0x020EE22C the window for the two places. On its left the place where the Digimon is now; the right one stays empty until
 * TargetPanel_ShowTarget. */
void TargetPanel_OpenPlaces(TargetPanelTask *task)
{
    WindowDesc desc;
    void *farm;

    desc.flags = WINDOW_NO_FRAME;
    desc.x = 0;
    desc.y = 7;
    desc.graphic = 0;
    desc.graphicX = 0;
    desc.graphicY = 7;
    desc.width = 32;
    desc.height = 2;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 64;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;

    task->placeWindow = Window_Open(&desc);
    Window_DrawText(task->placeWindow, 2, 0, 9, 2, Digimon_GetPlaceName(task->digimon), 0, FONT_00, DRAW_WHITE | DRAW_CENTERED);

    farm = Farm_FindByMember(task->digimon->id);
    task->placePictures[PICTURE_NOW] = NO_ICON;
    if (farm != 0) {
        task->placePictures[PICTURE_NOW] =
            Window_AddSprite(Terrain_GetPicture(Farm_GetTerrain(farm)), 20, 76, 1, 0, 0, 1, 0, task->placeWindow, -1);
    }
    task->placePictures[PICTURE_TARGET] = NO_ICON;
    task->target = -1;
}

/* 0x020EE344 the opposite of TargetPanel_OpenTitle */
void TargetPanel_CloseTitle(TargetPanelTask *task)
{
    if (task->titleWindow != NO_WINDOW) {
        Window_Close(task->titleWindow);
        task->titleWindow = NO_WINDOW;
    }
    if (task->graphic >= 0) {
        Graphic_Release(task->graphic);
        task->graphic = -1;
    }
}

/* 0x020EE380 the opposite of TargetPanel_OpenDigimon */
void TargetPanel_CloseDigimon(TargetPanelTask *task)
{
    s32 i;

    if (task->character != -1) {
        Character_RemoveMain(task->character);
        task->character = -1;
    }
    for (i = 0; i < ICON_COUNT; i++) {
        if (task->icons[i] >= 0) {
            Window_DeleteSprite(task->digimonWindow, task->icons[i]);
            task->icons[i] = NO_ICON;
        }
    }
    if (task->digimonWindow != NO_WINDOW) {
        Window_Close(task->digimonWindow);
        task->digimonWindow = NO_WINDOW;
    }
}

/* 0x020EE3F0 the opposite of TargetPanel_OpenPlaces */
void TargetPanel_ClosePlaces(TargetPanelTask *task)
{
    s32 i;

    for (i = 0; i < PICTURE_COUNT; i++) {
        if (task->placePictures[i] >= 0) {
            Window_DeleteSprite(task->placeWindow, task->placePictures[i]);
            task->placePictures[i] = NO_ICON;
        }
    }
    if (task->placeWindow != NO_WINDOW) {
        Window_Close(task->placeWindow);
        task->placeWindow = NO_WINDOW;
    }
}

/* 0x020EE444 the lid is closed, but the console must not sleep (wireless): switches off the screens, sound, keys and touch, and starts
 * the task that waits for the lid */
void Lid_Pause(void)
{
    LidTask *task;

    PM_SetLCDPower(0);
    Sound_PauseAll();
    Keys_Reset();
    Keys_SetDisabled(1);
    Touch_Reset();
    Touch_SetDisabled(1);
    task = Task_Create(Lid_Task, 0x130);
    task->onEnd = Lid_Resume;
    task->wait = LID_WAIT_FRAMES;
    gGameFlags |= GAME_FLAG_LID_PAUSE;
}

/* 0x020EE4A8 run function of the task: ends it when the lid is open, or when the console may sleep now (then NitroMain sees the closed
 * lid again and lets it sleep) */
void Lid_Task(void)
{
    LidTask *task;
    s32 wait;
    s32 closed;

    task = Task_GetCurrent();
    wait = task->wait;
    if (wait > 0) {
        task->wait = wait - 1;
        return;
    }
    closed = (*(u16 *)HW_BUTTON_XY_BUF & PAD_DETECT_FOLD_MASK) >> 15;       /* PAD_DetectFold of the SDK */
    if (closed != 0 && (gGameFlags & GAME_FLAG_SLEEP_ALLOWED) == 0) {
        return;
    }
    Task_End(Task_GetCurrent());
}

/* 0x020EE4FC end function of the task: the opposite of Lid_Pause */
void Lid_Resume(void)
{
    PM_SetLCDPower(1);
    Sound_ResumeAll();
    Keys_Reset();
    Keys_SetDisabled(0);
    Touch_Reset();
    Touch_SetDisabled(0);
    gGameFlags &= ~GAME_FLAG_LID_PAUSE;
}

/* 0x020EE53C the interrupt function of the vertical blank: counts the frame and sets the bit that OS_WaitVBlankIntr waits for (the SDK's
 * OS_SetIrqCheckFlag, a word near the end of the DTCM) */
void Game_VBlankInterrupt(void)
{
    u8 *dtcm;

    FrameCounter_Add();
    dtcm = (u8 *)SDK_AUTOLOAD_DTCM_START;
    dtcm += DTCM_IRQ_CHECK_PAGE;        /* a step of its own: the ROM adds it in the code */
    *(u32 *)(dtcm + DTCM_IRQ_CHECK) |= OS_IE_V_BLANK;
}
