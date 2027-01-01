/* arm9 0x02075C2C-0x02077480, 24 functions: the save screen and the task that loads the game.
 *   SaveScreen_   the screen "Save game progress?" with name, rank, place and play time of the save; the main menu opens it
 *   LoadGame_     only loads, without a picture; command 234 of the scripts waits for its result
 * A name that is not proven has "guess" in its comment. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/background_files.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* SaveScreenTask.state */
enum {
    SAVE_STATE_SET_UP = 0,
    SAVE_STATE_FADE_IN = 1,
    SAVE_STATE_START_CURSOR = 2,
    SAVE_STATE_ASK = 10,                /* SaveScreen_OnCursor goes on from here */
    SAVE_STATE_FADE_OUT = 900,
    SAVE_STATE_FADE_OUT_WAIT = 901,
    SAVE_STATE_FREE = 902,
    SAVE_STATE_END = 903,
    SAVE_STATE_START_SAVING = 1010,
    SAVE_STATE_SAVING = 1011,
    SAVE_STATE_SAVED = 1012,
    SAVE_STATE_SAVED_WAIT = 1013,       /* until the player confirms */
    SAVE_STATE_LEAVE = 9010,
    SAVE_STATE_FAILED = 9999,
    SAVE_STATE_FAILED_WAIT = 10000,     /* until the player confirms */
    SAVE_STATE_CARD_ERROR = 10009,
    SAVE_STATE_HALT = 10010             /* for ever: the player has to switch the console off */
};

/* LoadGameTask.state */
enum {
    LOAD_STATE_START = 0,
    LOAD_STATE_REQUEST = 10,
    LOAD_STATE_LOADING = 11,
    LOAD_STATE_DONE = 900,
    LOAD_STATE_END = 901
};

/* Answers of LoadGame_GetResult */
enum {
    LOAD_RUNNING = 0,
    LOAD_DONE = 1,
    LOAD_NO_SAVE = 2,                   /* no save, or a damaged one */
    LOAD_CARD_ERROR = 3
};

/* Answers of SaveRequest_Update */
enum {
    REQUEST_FAILED = 0,                 /* given up after an error of the card or the data */
    REQUEST_GOES_ON = 1,
    REQUEST_CARD_ERROR = -1             /* other error */
};

/* SaveScreen_ShowMessage: places in the two tables of sSaveMessageTables */
enum {
    MESSAGE_ASK_SAVE = 0,               /* "Save game progress?" */
    MESSAGE_SAVING = 1,
    MESSAGE_SAVED = 2,
    MESSAGE_FAILED = 3,                 /* "Could not save data... The Game Card may be broken." */
    MESSAGE_ASK_OVERWRITE = 4,          /* "Overwrite this data?" */
    MESSAGE_CARD_ERROR = 5,             /* "Could not save data. Please power off and re-insert the Game Card." */
    MESSAGE_COUNT = 6
};

/* Texts of Help_GetText */
enum {
    HELP_TEXT_FAILED = 42,
    HELP_TEXT_CARD_ERROR = 43,
    HELP_TEXT_SAVE_INFO = 75,           /* "Tamer Rank ... Location ... Play Time ... Tamer Points ..." */
    HELP_TEXT_SAVE_TIME = 76            /* hours:minutes:seconds */
};

/* The pictures of this screen, beside those of graphics.h */
enum {
    IMAGE_TITLE_SAVE = 0x188,
    BACKGROUND_INFO = 0x79,             /* the frame of the texts about the save */
    BACKGROUND_ANSWERS = 0xa8           /* the two answers, once with each of them chosen */
};

/* The three layers of the main screen that carry something */
enum {
    BG_INFO = 1,
    BG_TEXT = 2,                        /* the texts, and the frame at the lower edge */
    BG_ANSWERS = 3
};

/* The choice */
enum {
    ANSWER_SAVE = 0,
    ANSWER_LEAVE = 1,
    ANSWERS = 2
};

enum {
    NO_SAVED_MAP = 0xffff,              /* SaveInfo.map: there is no save */
    FRAME_MEMORY = -1,                  /* Text.buffer and Text.map: Text_Init takes memory for one frame */
    FADED_EXT_COLORS = 0x7fd            /* of an extended palette; 3 less than EXT_PALETTE_COLORS, why is not known */
};

/* ---- types ---- */

/* A text and the tiles it is drawn into; the owner is windows.c */
typedef struct {
    u32 flags;              /* 0x00: DRAW_ */
    s16 bg;                 /* 0x04 */
    s16 palette;            /* 0x06 */
    s16 color;              /* 0x08 */
    s16 tile;               /* 0x0a */
    s16 font;               /* 0x0c */
    s16 spacing;            /* 0x0e */
    s16 fixedWidth;         /* 0x10 */
    s16 width;              /* 0x12: tiles; 0 = not in use */
    s16 height;             /* 0x14 */
    s16 x;                  /* 0x16 */
    u32 y;                  /* 0x18: a halfword and a gap */
    s32 buffer;             /* 0x1c */
    s32 map;                /* 0x20 */
    u32 priorities;         /* 0x24: two halfwords, one for the background and one for sprites */
} Text;

/* A part of a screen that Background_CopyScreenMain copies to a background layer; the owner is display.c */
typedef struct {
    u8 bg;
    u8 pad1;
    s16 firstTile;
    s16 palette;
    s16 x;
    s16 y;
    s16 srcX;
    s16 srcY;
    s16 width;
    s16 height;
    u8 pad12[2];
    s32 src;                /* 0 = empty tiles */
    s16 srcWidth;
    s16 srcHeight;
} ScreenCopy;

/* The work area of the screen: four BgGraphics and the text at the upper edge */
typedef struct {
    u8 background[0x18];            /* 0x00: BACKGROUND_PATTERN, on both screens */
    u8 messageBackground[0x18];     /* 0x18: BACKGROUND_LOWER_FRAME, on the layer of the texts */
    u8 infoBackground[0x18];        /* 0x30: BACKGROUND_INFO */
    u8 answersBackground[0x18];     /* 0x48: BACKGROUND_ANSWERS */
    Text message;                   /* 0x60 */
} SaveScreenWork;

/* The task of the screen */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);            /* 0x10 */
    u8 pad14[8];
    u16 state;                      /* 0x1c: SAVE_STATE_ */
    u8 pad1e[2];
    SaveScreenWork *work;           /* 0x20 */
    s16 *choice;                    /* 0x24: ANSWER_SAVE or ANSWER_LEAVE */
    s32 cursor;                     /* 0x28: NO_TASK = none */
    s32 buttonsSprite;              /* 0x2c: the two buttons Back and Confirm at the lower left edge, which are touched there */
    u8 pad30[4];
    s32 titleSprite;                /* 0x34: title of the screen, "Save", in the lower right corner */
    s16 unusedTile;                 /* 0x38: 0x80 tiles that nobody uses */
    s16 nameTile;                   /* 0x3a: first tiles of the texts */
    s16 infoTile;                   /* 0x3c */
    s16 timeTile;                   /* 0x3e */
    s16 messageTile;                /* 0x40 */
    s16 answersTile;                /* 0x42: and of the picture with the answers */
    s32 hours;                      /* 0x44: the play time that is shown */
    s32 minutes;                    /* 0x48 */
    s32 seconds;                    /* 0x4c */
    s32 subPaletteCycle;            /* 0x50 */
    s32 mainPaletteCycle;           /* 0x54 */
    s32 requestResult;              /* 0x58: what SaveRequest_Update answered in this frame */
} SaveScreenTask;

/* The task that only loads */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);            /* 0x10 */
    u8 pad14[8];
    u16 state;                      /* 0x1c: LOAD_STATE_ */
} LoadGameTask;

/* For each MESSAGE_: its help text, and the row of tiles where it begins */
typedef struct {
    u16 ids[MESSAGE_COUNT];
} MessageTexts;

typedef struct {
    s16 rows[MESSAGE_COUNT];
} MessageRows;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void SaveScreen_OnEnd(void);
void SaveScreen_Free(SaveScreenTask *task);
void SaveScreen_Task(void);
void SaveScreen_ShowBackgrounds(SaveScreenTask *task);
void SaveScreen_DrawInfo(SaveScreenTask *task);
s32 SaveScreen_GetPlayTime(s32 *hours, s32 *minutes, s32 *seconds);
void SaveScreen_DrawPlayTime(SaveScreenTask *task);
void SaveScreen_ShowAnswers(SaveScreenTask *task);
void SaveScreen_ClearAnswers(void);
void SaveScreen_StartCursor(SaveScreenTask *task);
void SaveScreen_OnCursor(s32 place, s32 unused, void *cursor);
void SaveScreen_FreeBackgrounds(SaveScreenTask *task);
void SaveScreen_ClearVideo(void);
void SaveScreen_LoadFonts(void);
void SaveScreen_ReleaseFonts(void);
void SaveScreen_ClearMessage(void);
void SaveScreen_ShowMessage(SaveScreenTask *task, s32 message);
void LoadGame_OnEnd(void);
void LoadGame_DoNothing(void);
void LoadGame_Task(void);

/* ---- tables and variables ---- */

/* 0x021192A8 start values of the two local tables of SaveScreen_ShowMessage: help texts, by MESSAGE_, and their rows in tiles. The first six
 * numbers are read by nothing seen. */
static const u16 sSaveMessageTables[3 * MESSAGE_COUNT] = {
    4, 12, 12, 4, 10, 3,
    38, 40, 41, 42, 39, 43,
    2, 2, 2, 1, 2, 1
};
/* 0x02126C88 the two answers: x, y, width, height in pixels */
static s16 sSaveAnswerAreas[ANSWERS * 4] = {
    24, 128, 96, 32,
    120, 128, 96, 32
};

/* 0x02181C08 */
static struct {
    s32 loadResult;                 /* 0x00: of the loading: 0 = good or not over yet, 1 = given up, -1 = error of the card */
    LoadGameTask *loadTask;         /* 0x04: 0 = none */
    SaveScreenTask *screenTask;     /* 0x08: 0 = closed */
    s32 screenTaskId;               /* 0x0c */
} sSaveTasks;

/* ---- functions ---- */

/* 0x02075C2C opens the save screen. The console cannot be reset as long as it is open. */
void SaveScreen_Open(void)
{
    SaveScreenTask *task;

    Game_ForbidReset();
    Screen_SetMode(9);
    task = Task_Create(SaveScreen_Task, 0x11d);
    sSaveTasks.screenTaskId = Task_GetId(task);
    sSaveTasks.screenTask = task;
    task->onEnd = SaveScreen_OnEnd;
    task->work = HeapAlloc(sizeof(SaveScreenWork), 4);
    memset(task->work, 0, sizeof(SaveScreenWork));
    task->choice = HeapAlloc(4, 4);
    __builtin__clear(task->choice, 4);
    task->state = SAVE_STATE_SET_UP;
    task->cursor = NO_TASK;
    task->unusedTile = Video_AllocTilesMain(BG_TEXT, 128);
    task->nameTile = Video_AllocTilesMain(BG_TEXT, 5 * 2);
    task->infoTile = Video_AllocTilesMain(BG_TEXT, 19 * 6 * 2);
    task->timeTile = Video_AllocTilesMain(BG_TEXT, 9 * 2);
    task->messageTile = Video_AllocTilesMain(BG_TEXT, 128);
    task->answersTile = Video_AllocTilesMain(BG_TEXT, 128);
    task->hours = 0;
    task->minutes = 0;
    task->seconds = 0;
    Window_SetLayersSub(2, 1);
    Window_SetLayersMain(2, 1);
}

/* 0x02075DD0 called when the task ends */
void SaveScreen_OnEnd(void)
{
    Task_GetCurrent();
    sSaveTasks.screenTaskId = NO_TASK;
    sSaveTasks.screenTask = 0;
    Game_AllowReset();
}

/* 0x02075DF8 takes everything of the screen down, but not the task */
void SaveScreen_Free(SaveScreenTask *task)
{
    PaletteCycle_StopSub(task->subPaletteCycle);
    PaletteCycle_StopMain(task->mainPaletteCycle);
    Sprite_DeleteAllSub();
    Sprite_DeleteAllMain();
    if (task->cursor != NO_TASK) {
        Cursor_End(task->cursor);
        task->cursor = NO_TASK;
    }
    SaveScreen_FreeBackgrounds(task);
    if (task->work->message.width != 0 && task->work->message.height != 0) {
        Text_Free(&task->work->message);
        memset(&task->work->message, 0, sizeof(Text));
    }
    SaveScreen_ReleaseFonts();
    HeapFree(task->work);
    HeapFree(task->choice);
    SaveScreen_ClearVideo();
}

/* 0x02075EC0 */
u8 SaveScreen_IsClosed(void)
{
    return sSaveTasks.screenTask == 0;
}

/* 0x02075EE0 the task: asks, saves, tells the result, leaves. It also runs SaveRequest_Update in every frame; an error while it saves
 * empties gSaveInfo and goes to SAVE_STATE_FAILED. */
void SaveScreen_Task(void)
{
    SaveScreenTask *task = Task_GetCurrent();

    task->requestResult = SaveRequest_Update();
    if ((task->requestResult == REQUEST_CARD_ERROR || task->requestResult == REQUEST_FAILED) && task->state == SAVE_STATE_SAVING) {
        Game_ForbidSleep();
        Game_ForbidReset();
        MIi_CpuClear32(0, &gSaveInfo, sizeof(gSaveInfo));
        gSaveInfo.map = NO_SAVED_MAP;
        task->state = SAVE_STATE_FAILED;
    }

    switch (task->state) {
    case SAVE_STATE_SET_UP:
        SaveScreen_LoadFonts();
        task->buttonsSprite = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
        Sprite_SetAnimMain(task->buttonsSprite, 1, ANIM_FOREVER);
        task->titleSprite = Sprite_CreateMain(IMAGE_TITLE_SAVE, 164, 176, 14, 0);
        SaveScreen_ShowBackgrounds(task);
        SaveScreen_DrawInfo(task);
        SaveScreen_DrawPlayTime(task);
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        break;
    case SAVE_STATE_FADE_IN:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 1) {
            task->state++;
        }
        break;
    case SAVE_STATE_START_CURSOR:
        SaveScreen_StartCursor(task);
        SaveScreen_ShowAnswers(task);
        task->state = SAVE_STATE_ASK;
        break;
    case SAVE_STATE_ASK:
        break;
    case SAVE_STATE_START_SAVING:
        Sound_PlayEffect(SOUND_CONFIRM);
        MenuButtons_End();
        SaveRequest_Save();
        gSaveInfo.playTime = gSaveData.playTime;
        gSaveInfo.map = gSaveData.map.map;
        gSaveInfo.tamerRank = gSaveData.tamerRank;
        task->state++;
        break;
    case SAVE_STATE_SAVING:
        if (SaveRequest_IsDone() != 0) {
            task->state++;
        }
        break;
    case SAVE_STATE_SAVED:
        SaveScreen_DrawInfo(task);
        SaveScreen_DrawPlayTime(task);
        Sound_PlayEffect(SOUND_SAVED);
        SaveScreen_ShowMessage(task, MESSAGE_SAVED);
        task->state++;
        break;
    case SAVE_STATE_SAVED_WAIT:
        if (Keys_Pressed() & KEY_A) {
            MenuButtons_End();
            task->state = SAVE_STATE_LEAVE;
            return;
        }
        if ((Keys_Pressed() & KEY_B) || Touch_IsTapInside(0, 168, 56, 16) != 0) {
            task->state = SAVE_STATE_LEAVE;
        }
        return;
    case SAVE_STATE_LEAVE:
        Sound_PlayEffect(SOUND_CANCEL);
        task->state = SAVE_STATE_FADE_OUT;
        break;
    case SAVE_STATE_FAILED:
        if (task->requestResult == REQUEST_FAILED) {
            Game_AllowSleep();
            Game_AllowReset();
            SaveScreen_ShowMessage(task, MESSAGE_FAILED);
            task->state++;
        } else if (task->requestResult == REQUEST_CARD_ERROR) {
            Game_ForbidSleep();
            Game_ForbidReset();
            SaveScreen_ShowMessage(task, MESSAGE_CARD_ERROR);
            task->state = SAVE_STATE_CARD_ERROR;
        }
        break;
    case SAVE_STATE_FAILED_WAIT:
        if (Keys_Pressed() & KEY_A) {
            MenuButtons_End();
            task->state = SAVE_STATE_LEAVE;
            return;
        }
        if ((Keys_Pressed() & KEY_B) || Touch_IsTapInside(0, 168, 56, 16) != 0) {
            task->state = SAVE_STATE_LEAVE;
        }
        return;
    case SAVE_STATE_CARD_ERROR:
        PaletteEffect_EndMain(PALETTE_EFFECT_ALL);
        PaletteEffect_EndSub(PALETTE_EFFECT_ALL);
        Sound_StopMusic();
        Game_ForbidSleep();
        Game_ForbidReset();
        task->state = SAVE_STATE_HALT;
        break;
    case SAVE_STATE_HALT:
        break;
    case SAVE_STATE_FADE_OUT:
        if (task->cursor != NO_TASK) {
            Cursor_End(task->cursor);
            task->cursor = NO_TASK;
        }
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        break;
    case SAVE_STATE_FADE_OUT_WAIT:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 1) {
            task->state++;
        }
        break;
    case SAVE_STATE_FREE:
        SaveScreen_Free(task);
        task->state++;
        break;
    case SAVE_STATE_END:
        Task_End(task);
        sSaveTasks.screenTask = 0;
        break;
    default:
        break;
    }
}

/* 0x02076550 loads and shows the four backgrounds and writes the question: save, or overwrite if there is a save */
void SaveScreen_ShowBackgrounds(SaveScreenTask *task)
{
    Background_LoadSub(task->work->background, BACKGROUND_PATTERN, 0, 0);
    Background_ShowPartMain(task->work->background, 0, 14, 0, 0, 0, 0, 32, 32, 32, 32);
    task->subPaletteCycle = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
    task->mainPaletteCycle = PaletteCycle_StartMain(14 * 16 + 2, 14, 6, 1, PALETTE_ENDLESS);
    Background_LoadPartMain((struct BgGraphics *)task->work->infoBackground, BACKGROUND_INFO, BG_INFO, 6, 0, 0, 32, 0, 32, 24, 64, 64);
    Background_LoadPartAtTileMain(task->work->answersBackground, BACKGROUND_ANSWERS, BG_TEXT, 3, 3, 16, 1, 11, 26, 4, 64, 32,
        (s16)(task->answersTile + 1));
    Background_LoadMain(task->work->messageBackground, BACKGROUND_LOWER_FRAME, BG_TEXT, 2);
    if (gSaveInfo.map == NO_SAVED_MAP) {
        SaveScreen_ShowMessage(task, MESSAGE_ASK_SAVE);
    } else {
        SaveScreen_ShowMessage(task, MESSAGE_ASK_OVERWRITE);
    }
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
}

/* 0x0207676C writes the player's name, then the lines with Tamer Rank and Location of the save. Without a save there are minus
 * signs. The third insert of the text, the Tamer Points, is not set here. */
void SaveScreen_DrawInfo(SaveScreenTask *task)
{
    Text text;
    u16 *dashes;
    u16 *letters;

    Text_StartWhite();
    if (gSaveInfo.map != NO_SAVED_MAP) {
        text.bg = BG_TEXT;
        text.tile = task->nameTile;
        text.font = FONT_00;
        text.width = 5;
        text.height = 2;
        text.buffer = (s32)Video_AllocForFrame(5 * 2 * TILE_BYTES_16);
        text.map = (s32)Video_AllocForFrame(5 * 2 * sizeof(u16));
        text.flags = DRAW_NORMAL;
        Text_Init(&text);
        Text_Draw(&text, (u16 *)gSaveData.name, 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(23, 7, &text);
        if (text.width != 0 && text.height != 0) {
            Text_Free(&text);
            __clear(&text, sizeof(text));
        }
        TextInsert_SetText(0, TamerRank_GetName(gSaveInfo.tamerRank));
        TextInsert_SetText(1, Place_GetNameOfMap(gSaveInfo.map));
    } else {
        dashes = Video_AllocForFrame(9 * sizeof(u16));
        dashes[0] = dashes[1] = dashes[2] = dashes[3] = dashes[4] = LETTER_MINUS;
        dashes[5] = LETTER_END;
        text.bg = BG_TEXT;
        text.tile = task->nameTile;
        text.font = FONT_00;
        text.width = 5;
        text.height = 2;
        text.buffer = (s32)Video_AllocForFrame(5 * 2 * TILE_BYTES_16);
        text.map = (s32)Video_AllocForFrame(5 * 2 * sizeof(u16));
        text.flags = DRAW_NORMAL;
        Text_Init(&text);
        Text_Draw(&text, dashes, 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(23, 7, &text);
        if (text.width != 0 && text.height != 0) {
            Text_Free(&text);
            __clear(&text, sizeof(text));
        }
        dashes[0] = dashes[1] = dashes[2] = dashes[3] = dashes[4] = dashes[5] = dashes[6] = dashes[7] = LETTER_MINUS;
        dashes[8] = LETTER_END;
        TextInsert_SetText(0, dashes);
        TextInsert_SetText(1, dashes);
    }
    letters = Text_Expand(Help_GetText(HELP_TEXT_SAVE_INFO));
    text.bg = BG_TEXT;
    text.tile = task->infoTile;
    text.font = FONT_00;
    text.width = 19;
    text.height = 6;
    text.buffer = (s32)Video_AllocForFrame(19 * 6 * TILE_BYTES_16);
    text.map = (s32)Video_AllocForFrame(19 * 6 * sizeof(u16));
    text.flags = DRAW_NORMAL;
    Text_Init(&text);
    Text_Draw(&text, letters, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(10, 10, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __clear(&text, sizeof(text));
    }
    Text_EndWhite();
}

/* 0x02076A5C the play time of the save; each of the three pointers may be 0. Answers the whole time in steps of 1/64 second. */
s32 SaveScreen_GetPlayTime(s32 *hours, s32 *minutes, s32 *seconds)
{
    s32 time = gSaveInfo.playTime;

    if (seconds != 0) {
        *seconds = (time % PLAY_TIME_MINUTE) / PLAY_TIME_SECOND;
    }
    if (minutes != 0) {
        *minutes = (time % PLAY_TIME_HOUR) / PLAY_TIME_MINUTE;
    }
    if (hours != 0) {
        *hours = time / PLAY_TIME_HOUR;
    }
    return time;
}

/* 0x02076B14 writes the play time of the save, if it is not the one that stands there; nothing for 0:00:00 when the screen opens */
void SaveScreen_DrawPlayTime(SaveScreenTask *task)
{
    s32 hours;
    s32 minutes;
    s32 seconds;
    Text text;
    u16 *number;
    u16 *letters;

    SaveScreen_GetPlayTime(&hours, &minutes, &seconds);
    if (task->hours == hours && task->minutes == minutes && task->seconds == seconds) {
        return;
    }
    task->hours = hours;
    task->minutes = minutes;
    task->seconds = seconds;
    Text_StartWhite();
    number = Video_AllocForFrame(4 * sizeof(u16));
    Text_FromNumber(hours, 3, number, 0);
    TextInsert_SetText(0, number);
    number = Video_AllocForFrame(3 * sizeof(u16));
    Text_FromNumber(minutes, 2, number, NUMBER_ZEROS);
    TextInsert_SetText(1, number);
    number = Video_AllocForFrame(3 * sizeof(u16));
    Text_FromNumber(seconds, 2, number, NUMBER_ZEROS);
    TextInsert_SetText(2, number);
    letters = Text_Expand(Help_GetText(HELP_TEXT_SAVE_TIME));
    text.bg = BG_TEXT;
    text.tile = task->timeTile;
    text.font = FONT_00;
    text.width = 9;
    text.height = 2;
    text.buffer = FRAME_MEMORY;
    text.map = FRAME_MEMORY;
    text.flags = DRAW_FIXED_WIDTH;
    Text_Init(&text);
    Text_Draw(&text, letters, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(21, 14, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __clear(&text, sizeof(text));
    }
    Text_EndWhite();
}

/* 0x02076CB0 shows the picture with the two answers in one of its two forms, by the choice */
void SaveScreen_ShowAnswers(SaveScreenTask *task)
{
    if (*task->choice == ANSWER_SAVE) {
        Background_ShowPartAtTileMain(task->work->answersBackground, BG_TEXT, 3, 3, 16, 1, 11, 26, 4, 64, 32, task->answersTile + 1);
    } else {
        Background_ShowPartAtTileMain(task->work->answersBackground, BG_TEXT, 3, 3, 16, 1, 16, 26, 4, 64, 32, task->answersTile + 1);
    }
}

/* 0x02076D98 takes this picture away */
void SaveScreen_ClearAnswers(void)
{
    Window_ClearTextLayerMain(3, 16, 26, 4);
}

/* 0x02076DB4 starts the cursor over the two answers; it stands on "do not save" */
void SaveScreen_StartCursor(SaveScreenTask *task)
{
    s32 i;

    *task->choice = ANSWER_LEAVE;
    task->cursor = Cursor_Create(CURSOR_NO_WRAP, *task->choice, SaveScreen_OnCursor);
    for (i = 0; i < ANSWERS; i++) {
        Cursor_AddRect(sSaveAnswerAreas[i * 4], sSaveAnswerAreas[i * 4 + 1], sSaveAnswerAreas[i * 4 + 2], sSaveAnswerAreas[i * 4 + 3], 0,
            task->cursor);
    }
}

/* 0x02076E38 function of the cursor, every frame: shows the new choice; A, the button for it or a tap on an answer takes it, B or the
 * back button leaves */
void SaveScreen_OnCursor(s32 place, s32 unused, void *cursor)
{
    SaveScreenTask *task = Task_GetById(sSaveTasks.screenTaskId);
    s32 cursorId = Task_GetId(cursor);
    s32 isChanged = 0;

    if (place != -1 && *task->choice != place) {
        *task->choice = place;
        isChanged = 1;
    }
    if (isChanged == 1) {
        SaveScreen_ShowAnswers(task);
    }
    if (((Keys_Pressed() & KEY_A) != 0 && Touch_IsHeld() == 0) || Touch_IsTapInside(56, 168, 56, 16) != 0) {
        MenuButtons_End();
        if (task->cursor != NO_TASK) {
            Cursor_End(task->cursor);
            task->cursor = NO_TASK;
        }
        SaveScreen_ClearAnswers();
        if (*task->choice != ANSWER_SAVE) {
            task->state = SAVE_STATE_LEAVE;
            return;
        }
        Game_IgnoreLid();
        SaveScreen_ShowMessage(task, MESSAGE_SAVING);
        task->state = SAVE_STATE_START_SAVING;
        return;
    }
    if (Cursor_TakeTap(cursorId) != 0) {
        MenuButtons_End();
        if (task->cursor != NO_TASK) {
            Cursor_End(task->cursor);
            task->cursor = NO_TASK;
        }
        SaveScreen_ClearAnswers();
        if (*task->choice != ANSWER_SAVE) {
            task->state = SAVE_STATE_LEAVE;
            return;
        }
        Game_IgnoreLid();
        SaveScreen_ShowMessage(task, MESSAGE_SAVING);
        task->state = SAVE_STATE_START_SAVING;
        return;
    }
    if ((Keys_Pressed() & KEY_B) != 0 || Touch_IsTapInside(0, 168, 56, 16) != 0) {
        task->state = SAVE_STATE_LEAVE;
    }
}

/* 0x02076FC4 */
void SaveScreen_FreeBackgrounds(SaveScreenTask *task)
{
    Background_Free(task->work->background);
    Background_Free(task->work->infoBackground);
    Background_Free(task->work->messageBackground);
    Background_Free(task->work->answersBackground);
}

/* 0x02076FFC clears the video memory of both screens and takes the banks away */
void SaveScreen_ClearVideo(void)
{
    MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    reg_G2_BLDCNT = 0;
    MIi_CpuClearFast(0, (void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x020770A4 */
void SaveScreen_LoadFonts(void)
{
    Font_LoadMain(FONT_B00, 3, 1);
    Font_LoadMain(FONT_00, 2, 0);
}

/* 0x020770CC */
void SaveScreen_ReleaseFonts(void)
{
    Font_ReleaseMain(FONT_B00);
    Font_ReleaseMain(FONT_00);
}

/* 0x020770E4 empties the two rows of the message */
void SaveScreen_ClearMessage(void)
{
    ScreenCopy copy;

    copy.bg = BG_TEXT;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 2;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = SCREEN_TILES_X;
    copy.height = 2;
    copy.src = 0;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);
}

/* 0x02077138 writes one of the MESSAGE_ texts at the upper edge; the two about errors have two lines */
void SaveScreen_ShowMessage(SaveScreenTask *task, s32 message)
{
    MessageTexts texts;
    MessageRows places;
    s32 textId;
    s32 height;
    Text *text;
    u16 *letters;

    texts = *(const MessageTexts *)&sSaveMessageTables[MESSAGE_COUNT];
    places = *(const MessageRows *)&sSaveMessageTables[2 * MESSAGE_COUNT];
    SaveScreen_ClearMessage();
    textId = texts.ids[message];
    letters = Help_GetText(textId);
    Text_GetLength(letters);
    textId = texts.ids[message];
    if (task->work->message.width != 0 && task->work->message.height != 0) {
        Text_Free(&task->work->message);
        memset(&task->work->message, 0, sizeof(Text));
    }
    text = &task->work->message;
    text->bg = BG_TEXT;
    text->tile = task->messageTile;
    text->font = FONT_B00;
    text->width = 30;
    height = 2;
    switch (textId) {
    case HELP_TEXT_FAILED:
    case HELP_TEXT_CARD_ERROR:
        height = 4;
        break;
    }
    text->height = height;
    text->buffer = FRAME_MEMORY;
    text->map = FRAME_MEMORY;
    text->flags = DRAW_CENTERED;
    Text_Init(text);
    Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(1, places.rows[message], text);
}

/* 0x0207728C starts to load the save; LoadGame_GetResult tells when it is over. Its only caller, a script command (0x0203F480), hands
 * over the script thread, which it does not read. */
void LoadGame_Start(void *thread)
{
    LoadGameTask *task;

    Game_ForbidReset();
    task = Task_Create(LoadGame_Task, 0x126);
    sSaveTasks.loadTask = task;
    task->onEnd = LoadGame_OnEnd;
    task->state = LOAD_STATE_START;
    sSaveTasks.loadResult = 0;
}

/* 0x020772D0 called when the task ends */
void LoadGame_OnEnd(void)
{
    Task_GetCurrent();
    sSaveTasks.loadTask = 0;
    Game_AllowReset();
}

/* 0x020772F0 empty; LoadGame_Task calls it at the end */
void LoadGame_DoNothing(void)
{
}

/* 0x020772F4 answers one of LOAD_RUNNING, LOAD_DONE, LOAD_NO_SAVE, LOAD_CARD_ERROR */
u8 LoadGame_GetResult(void)
{
    if (sSaveTasks.loadResult == 1) {
        return LOAD_NO_SAVE;
    }
    if (sSaveTasks.loadResult == -1) {
        return LOAD_CARD_ERROR;
    }
    if (sSaveTasks.loadTask == 0) {
        return LOAD_DONE;
    }
    return LOAD_RUNNING;
}

/* 0x02077334 the task: loads the save and fills gSaveInfo from it, or empties gSaveInfo after an error */
void LoadGame_Task(void)
{
    LoadGameTask *task = Task_GetCurrent();
    s32 result;

    switch (task->state) {
    case LOAD_STATE_START:
        task->state = LOAD_STATE_REQUEST;
        break;
    case LOAD_STATE_REQUEST:
        SaveRequest_Update();
        SaveRequest_Load();
        task->state++;
        break;
    case LOAD_STATE_LOADING:
        result = SaveRequest_Update();
        if (result != REQUEST_GOES_ON) {
            if (result == REQUEST_FAILED) {
                sSaveTasks.loadResult = 1;
            } else if (result == REQUEST_CARD_ERROR) {
                sSaveTasks.loadResult = -1;
            }
            MIi_CpuClear32(0, &gSaveInfo, sizeof(gSaveInfo));
            gSaveInfo.map = NO_SAVED_MAP;
            task->state = LOAD_STATE_DONE;
            break;
        }
        if (SaveRequest_IsDone() != 0) {
            gSaveInfo.playTime = gSaveData.playTime;
            gSaveInfo.map = gSaveData.map.map;
            gSaveInfo.tamerRank = gSaveData.tamerRank;
            task->state = LOAD_STATE_DONE;
        }
        break;
    case LOAD_STATE_DONE:
        LoadGame_DoNothing();
        task->state++;
        break;
    case LOAD_STATE_END:
        Task_End(task);
        break;
    }
}
