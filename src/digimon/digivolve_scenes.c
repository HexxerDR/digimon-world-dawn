/* arm9 0x02077924-0x0207A51C, 35 functions, with their tables (0x021192CC-0x02119344, all local) and variables (0x02181C38 on).
 * Two scenes and the texts in them:
 *   DigivolveScene_   one Digimon turns into another: "... digivolved!!" or "... degenerated!!" (0x02077940, 0x02077A44)
 *   Digiconvert_      a new Digimon is born from Scan Data: "Digiconvert!!!" (0x02078664)
 *   SlidingText_      0x0207A04C lets a text slide over the screen; overlay 8 uses it too
 * 0x0207A014 stores in the first word of sDigivolveScenes, so the sliding texts belong to this file. */
#include "types.h"
#include "shared/background_files.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/video.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* The movie runs all the time behind the Digimon: first a part that repeats, then the part with the change, then the first
 * again. States that both scenes have. "Old" is the Digimon before, in Digiconvert_Task the sprite in its place. */
enum {
    SCENE_SET_UP = 0,
    SCENE_FADE_IN = 1,
    SCENE_SHOW_OLD = 10,            /* all white */
    SCENE_SHOW_OLD_DONE = 11,
    SCENE_OLD_APPEARS = 20,         /* from white to its colours */
    SCENE_OLD_APPEARS_DONE = 21,
    SCENE_FIRST_TEXT = 30,
    SCENE_FIRST_TEXT_WAIT = 31,
    SCENE_FIRST_TEXT_DONE = 32,
    SCENE_START_WHITE = 40,
    SCENE_TO_WHITE = 41,            /* the old one and the movie */
    SCENE_CHANGE_MOVIE = 42,
    SCENE_CHANGE_MOVIE_WAIT = 43,
    SCENE_HIDE_OLD = 50,
    SCENE_SHOW_NEW = 51,            /* all white */
    SCENE_SHOW_NEW_DONE = 52,
    SCENE_MOVIE_APPEARS = 60,       /* from white to its colours */
    SCENE_MOVIE_APPEARS_DONE = 61,
    SCENE_END_MOVIE = 62,           /* the repeating part follows */
    SCENE_END_MOVIE_WAIT = 63,
    SCENE_NEW_APPEARS = 65,
    SCENE_NEW_APPEARS_DONE = 66,
    SCENE_LAST_TEXTS = 70,
    SCENE_LAST_TEXTS_WAIT = 71,
    SCENE_FADE_OUT = 90,
    SCENE_FREE = 91,
    SCENE_END = 100
};

/* only DigivolveScene_Task */
enum {
    SCENE_TRAIT_TEXT = 80,          /* "Gained new trait!" */
    SCENE_TRAIT_TEXT_WAIT = 81
};

/* only Digiconvert_Task: the sub screen flashes white twice while the Scan Data runs down, then shows the real values */
enum {
    CONVERT_TO_WHITE_1 = 80,
    CONVERT_FROM_WHITE_1 = 81,
    CONVERT_TO_WHITE_2 = 82,
    CONVERT_FROM_WHITE_2 = 83,
    CONVERT_TO_WHITE_3 = 84,
    CONVERT_CREATE_DIGIMON = 85,    /* as soon as the screen is white */
    CONVERT_FROM_WHITE_3 = 86,
    CONVERT_FROM_WHITE_3_WAIT = 87,
    CONVERT_WAIT_KEY = 88
};

/* SlidingTextTask.state */
enum {
    SLIDE_IN = 0,
    SLIDE_WAIT = 1,
    SLIDE_OUT = 2,
    SLIDE_END = 3
};

/* DigivolveScene_GetMessage */
enum {
    MESSAGE_DIGIVOLVED = 0,         /* "... digivolved!!", with the old species */
    MESSAGE_STAGE = 1,              /* "... Digimon", with the stage of the new one */
    MESSAGE_NEW_NAME = 2,           /* "...!!!" */
    MESSAGE_NEW_TRAIT = 3,          /* "Gained new trait!" */
    MESSAGE_DEGENERATED = 10,       /* the same four for the way back */
    MESSAGE_DEGENERATED_STAGE = 11,
    MESSAGE_DEGENERATED_NAME = 12,
    MESSAGE_DEGENERATED_TRAIT = 13,
    MESSAGE_CONVERT = 20,           /* "Digiconvert!!!" */
    MESSAGE_CONVERT_STAGE = 21,     /* "... Digimon" */
    MESSAGE_BORN = 22,              /* "... is born!!!" */
    MESSAGE_COUNT = 30,
    NO_SPECIES = -1                 /* the text has no names */
};

enum {
    SLIDING_TEXTS = 4,
    SLIDE_WAIT_FRAMES = 60,
    SCENE_WAIT_FRAMES = 60,         /* before the old Digimon appears */

    TASK_PRIORITY = 0x123,
    ALL_WHITE = 31,                 /* brightness of a palette */
    PICTURE_X = 128,                /* where the Digimon stand; BattlePicture_GetOffset comes to it */
    PICTURE_Y = 136,
    NOT_KNOWN = 0xff,               /* DigimonData.expCurve and personality */

    IMAGE_PERCENT = 0x252,          /* "%" behind the Scan Data */
    IMAGE_DIGITS = 0x253            /* the animation is the digit */
};

/* ---- types ---- */

/* the first scene's task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    u16 state;              /* 0x1c: SCENE_ */
    s16 timer;              /* 0x1e */
    s16 wait;               /* 0x20 */
    u16 oldPalette;         /* 0x22: extended palettes of the two pictures */
    u16 newPalette;         /* 0x24 */
    u16 movie;              /* 0x26: 0-4, by the stage of the new Digimon */
    s32 oldPicture;         /* 0x28 */
    s32 newPicture;         /* 0x2c */
    s32 oldSpecies;         /* 0x30 */
    s32 newSpecies;         /* 0x34 */
    u8 pad38[8];
    void *oldSprite;        /* 0x40: the objects of overlay 1; only stored */
    void *newSprite;        /* 0x44 */
    s32 upperText;          /* 0x48: task ids of sliding texts */
    s32 lowerText;          /* 0x4c */
    u8 degenerate;          /* 0x50: 1 = the other messages */
} DigivolveTask;

/* the second scene's block of the heap */
typedef struct {
    BgGraphics background;
    DigimonData digimon;    /* 0x18: shown in the panels */
} ConvertWork;

/* the second scene's task (DWDS struct ConvertTask) */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    ConvertWork *work;      /* 0x1c */
    u16 state;              /* 0x20: SCENE_, CONVERT_ */
    s16 timer;              /* 0x22 */
    s16 wait;               /* 0x24 */
    u16 oldPalette;         /* 0x26: palette of oldSprite */
    u16 newPalette;         /* 0x28: extended palette of the Digimon */
    u16 movie;              /* 0x2a: 0-4, by the stage of the Digimon */
    s32 picture;            /* 0x2c */
    s32 species;            /* 0x30 */
    s32 oldSprite;          /* 0x34: number of the sprite 0xdd that stands there before the Digimon */
    void *oldSpriteObject;  /* 0x38: only stored; Sprite_GetMain(0), whatever number oldSprite has */
    void *newSprite;        /* 0x3c: the object of overlay 1; only stored */
    s32 upperText;          /* 0x40: task ids of sliding texts */
    s32 lowerText;          /* 0x44 */
    u8 windows[3];          /* 0x48: profile panel, status panel, Scan Data; NO_WINDOW = none */
    s32 paletteCycle;       /* 0x4c */
} ConvertTask;

/* one value for each of the five movies */
typedef struct {
    u16 frames[5];
} MovieFrames;

/* the task of one sliding text; x in pixels, with a fraction */
typedef struct {
    u8 pad0[0x1c];
    u16 state;              /* 0x1c: SLIDE_ */
    s32 spriteText;         /* 0x20: task id */
    s16 y;                  /* 0x24 */
    s16 goalX;              /* 0x26: where it waits; only stored */
    s16 endX;               /* 0x28: where it goes after the wait */
    Split32 x;              /* 0x2c */
    s32 speed;              /* 0x30: rises by 1 in every frame, from below 0; the text moves by its square / 16 */
    u8 toLeft;              /* 0x34 */
    u8 waitKey;             /* 0x35: 1 = waits for A, 0 = for SLIDE_WAIT_FRAMES */
    s16 timer;              /* 0x36 */
} SlidingTextTask;

/* the text object of 0203C984 (SpriteTextMain) */
typedef struct {
    u8 pad0[0x3c];
    s16 width;              /* 0x3c: pixels */
} SpriteText;

/* ---- the functions of this file ---- */

s32 SlidingText_Start(u16 *letters, s32 startX, s16 y, s32 goalX, s16 endX, u8 waitKey);
u8 SlidingText_IsDone(s32 id);
s32 SlidingText_Find(s32 id);
void SlidingText_Task(void);

void DigivolveScene_Task(void);
void Digiconvert_Open(s32 species);
void Digiconvert_OnEnd(void);
void Digiconvert_Free(ConvertTask *task);
void Digiconvert_LoadBackground(ConvertTask *task);
void Digiconvert_FreeBackground(ConvertTask *task);
void Digiconvert_ShowBackground(ConvertTask *task);
void Digiconvert_LoadPanelGraphic(void);
void Digiconvert_ReleasePanelGraphic(void);
void Digiconvert_LoadFonts(void);
void Digiconvert_ReleaseFonts(void);
void Digiconvert_OpenPanels(ConvertTask *task);
void Digiconvert_CreateDigimon(ConvertTask *task);
void Digiconvert_ClosePanels(void);
void Digiconvert_ShowScanData(s32 species, s32 x, s32 y);
void Digiconvert_LowerScanData(s32 species);
void Digiconvert_ClearScanData(s32 species);
void Digiconvert_Task(void);
u16 *DigivolveScene_GetMessage(s32 message, s32 species);

/* ---- tables and variables ---- */

/* The running sliding texts and the running scenes. (The compiler puts variables without a start value in reverse.) */
/* 0x02181C50 task ids, NO_TASK = free */
static s32 sSlidingTextTasks[SLIDING_TEXTS];
/* 0x02181C38 */
static struct {
    u16 textPalette;            /* 0x00: of the sliding texts */
    ConvertTask *convertTask;   /* 0x04: 0 = not running */
    s32 digivolveTaskId;        /* 0x08 */
    s32 newDigimonId;           /* 0x0c: DigimonData.id of the Digimon that was made last */
    s32 convertTaskId;          /* 0x10 */
    DigivolveTask *digivolveTask;   /* 0x14: 0 = not running */
} sDigivolveScenes;

/* ---- functions ---- */

/* 0x02077924 called when the task ends */
void DigivolveScene_OnEnd(void)
{
    sDigivolveScenes.digivolveTaskId = NO_TASK;
    sDigivolveScenes.digivolveTask = NULL;
}

/* 0x02077940 starts the scene in which a Digimon digivolves; nothing if it runs already */
void DigivolveScene_Digivolve(s32 oldSpecies, s32 newSpecies)
{
    DigivolveTask *task;

    if (sDigivolveScenes.digivolveTask != NULL) {
        return;
    }
    SlidingText_Init();
    task = Task_Create(DigivolveScene_Task, TASK_PRIORITY);
    sDigivolveScenes.digivolveTaskId = Task_GetId(task);
    sDigivolveScenes.digivolveTask = task;
    task->state = SCENE_SET_UP;
    task->timer = 0;
    task->wait = 0;
    task->oldPalette = 0;
    task->newPalette = 1;
    task->oldSpecies = oldSpecies;
    task->newSpecies = newSpecies;
    task->oldPicture = Species_GetBattleSprite(oldSpecies);
    task->newPicture = Species_GetBattleSprite(newSpecies);
    switch (Species_GetStage(newSpecies)) {
    case STAGE_IN_TRAINING:
        task->movie = 4;
        break;
    case STAGE_ROOKIE:
        task->movie = 0;
        break;
    case STAGE_CHAMPION:
        task->movie = 1;
        break;
    case STAGE_ULTIMATE:
    case 5:
        task->movie = 2;
        break;
    case STAGE_MEGA:
        task->movie = 3;
        break;
    }
    task->degenerate = 0;
    task->onEnd = DigivolveScene_OnEnd;
}

/* 0x02077A44 the same with the messages for a Digimon that degenerates */
void DigivolveScene_Degenerate(s32 oldSpecies, s32 newSpecies)
{
    DigivolveTask *task;

    if (sDigivolveScenes.digivolveTask != NULL) {
        return;
    }
    SlidingText_Init();
    task = Task_Create(DigivolveScene_Task, TASK_PRIORITY);
    sDigivolveScenes.digivolveTaskId = Task_GetId(task);
    sDigivolveScenes.digivolveTask = task;
    task->state = SCENE_SET_UP;
    task->timer = 0;
    task->wait = 0;
    task->oldPalette = 0;
    task->newPalette = 1;
    task->oldSpecies = oldSpecies;
    task->newSpecies = newSpecies;
    task->oldPicture = Species_GetBattleSprite(oldSpecies);
    task->newPicture = Species_GetBattleSprite(newSpecies);
    switch (Species_GetStage(newSpecies)) {
    case STAGE_IN_TRAINING:
        task->movie = 4;
        break;
    case STAGE_ROOKIE:
        task->movie = 0;
        break;
    case STAGE_CHAMPION:
        task->movie = 1;
        break;
    case STAGE_ULTIMATE:
    case 5:
        task->movie = 2;
        break;
    case STAGE_MEGA:
        task->movie = 3;
        break;
    }
    task->degenerate = 1;
    task->onEnd = DigivolveScene_OnEnd;
}

/* 0x02077B48 what other files call */
void DigivolveScene_StartDigivolve(s32 oldSpecies, s32 newSpecies)
{
    DigivolveScene_Digivolve(oldSpecies, newSpecies);
}

/* 0x02077B54 the same for degenerating */
void DigivolveScene_StartDegenerate(s32 oldSpecies, s32 newSpecies)
{
    DigivolveScene_Degenerate(oldSpecies, newSpecies);
}

/* 0x02077B60 the task, on the main screen: shows the old Digimon in front of a movie, fades it to white, shows the new one and
 * writes what has happened */
void DigivolveScene_Task(void)
{
    MovieFrames roundFirst = {0};
    MovieFrames roundLast = {29, 29, 29, 29, 29};
    MovieFrames changeFirst = {30, 30, 30, 30, 30};
    MovieFrames changeLast = {0xffff, 0xffff, 0xffff, 0xffff, 0xffff};      /* to the end */
    DigivolveTask *task;
    s16 brightness;
    PictureOffset *offset;

    task = Task_GetCurrent();
    switch (task->state) {
    case SCENE_SET_UP:
        Sound_PlayMusic(MUSIC_CHANGE);
        Movie_Play(task->movie, roundFirst.frames[task->movie], roundLast.frames[task->movie], ANIM_FOREVER);
        BattleSprite_Start(0x200, -1);
        offset = BattlePicture_GetOffset(task->oldPicture);
        BattleSprite_Create(task->oldPicture, offset->x + PICTURE_X, offset->y + PICTURE_Y, task->oldPalette, 0, 0, 0, 0,
                            BATTLE_SPRITE_MAIN);
        task->oldSprite = BattleSprite_Get(0, BATTLE_SPRITE_MAIN);
        offset = BattlePicture_GetOffset(task->newPicture);
        BattleSprite_Create(task->newPicture, offset->x + PICTURE_X, offset->y + PICTURE_Y, task->newPalette, 1, 1, 0, 0,
                            BATTLE_SPRITE_MAIN);
        task->newSprite = BattleSprite_Get(1, BATTLE_SPRITE_MAIN);
        SlidingText_LoadFont(15, 0);
        Palette_FadeInMain(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeInMain(COLORS_BG_EXT, 0x7fd, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ_EXT, 0x7fd, 0, 0, 4);
        task->state++;
        return;
    case SCENE_FADE_IN:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        task->wait++;
        if (task->wait < SCENE_WAIT_FRAMES) {
            return;
        }
        task->wait = 0;
        task->state = SCENE_SHOW_OLD;
        return;
    case SCENE_SHOW_OLD:
        BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
        Palette_SetBrightnessMain(task->oldPalette * 256 + COLORS_OBJ_EXT, 0x100, ALL_WHITE);
        Palette_MarkChangedMain();
        task->state++;
        return;
    case SCENE_SHOW_OLD_DONE:
        task->timer = 0;
        task->state = SCENE_OLD_APPEARS;
        return;
    case SCENE_OLD_APPEARS:
        task->timer++;
        brightness = ALL_WHITE - task->timer / 2;
        Palette_SetBrightnessMain(task->oldPalette * 256 + COLORS_OBJ_EXT, 0x100, brightness);
        Palette_MarkChangedMain();
        if (brightness > 0) {
            return;
        }
        task->timer = 0;
        task->state++;
        return;
    case SCENE_OLD_APPEARS_DONE:
        task->state = SCENE_FIRST_TEXT;
        return;
    case SCENE_FIRST_TEXT:
        Sound_PlayEffect(SOUND_SLIDING_TEXT);
        if (task->degenerate) {
            task->lowerText =
                SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_DEGENERATED, task->oldSpecies), 0, 172, 248, 512, 0);
        } else {
            task->lowerText =
                SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_DIGIVOLVED, task->oldSpecies), 0, 172, 248, 512, 0);
        }
        task->state++;
        return;
    case SCENE_FIRST_TEXT_WAIT:
        if (SlidingText_IsDone(task->lowerText) == 0) {
            return;
        }
        task->state++;
        return;
    case SCENE_FIRST_TEXT_DONE:
        task->state = SCENE_START_WHITE;
        return;
    case SCENE_START_WHITE:
        task->timer = 0;
        task->state++;
        return;
    case SCENE_TO_WHITE:
        task->timer++;
        brightness = task->timer / 3;
        Palette_SetBrightnessMain(task->oldPalette * 256 + COLORS_OBJ_EXT, 0x100, brightness);
        Palette_SetBrightnessMain(COLORS_BG_EXT, 0x100, brightness);
        Palette_MarkChangedMain();
        if (brightness < ALL_WHITE) {
            return;
        }
        task->timer = 0;
        task->state++;
        return;
    case SCENE_CHANGE_MOVIE:
        Movie_SetNextRange(changeFirst.frames[task->movie], changeLast.frames[task->movie], ANIM_FOREVER);
        task->wait = 0;
        task->state++;
        /* and on */
    case SCENE_CHANGE_MOVIE_WAIT:
        task->wait++;
        if (task->wait < 4) {
            return;
        }
        task->wait = 0;
        task->state = SCENE_HIDE_OLD;
        return;
    case SCENE_HIDE_OLD:
        BattleSprite_AddFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
        task->state++;
        return;
    case SCENE_SHOW_NEW:
        BattleSprite_ClearFlags(1, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
        Palette_SetBrightnessMain(task->newPalette * 256 + COLORS_OBJ_EXT, 0x100, ALL_WHITE);
        Palette_MarkChangedMain();
        task->state++;
        return;
    case SCENE_SHOW_NEW_DONE:
        task->timer = 0;
        task->state = SCENE_MOVIE_APPEARS;
        return;
    case SCENE_MOVIE_APPEARS:
        task->timer++;
        brightness = ALL_WHITE - task->timer;
        Palette_SetBrightnessMain(COLORS_BG_EXT, 0x100, brightness);
        Palette_MarkChangedMain();
        if (brightness > 0) {
            return;
        }
        task->timer = 0;
        task->state++;
        return;
    case SCENE_MOVIE_APPEARS_DONE:
        task->state++;
        return;
    case SCENE_END_MOVIE:
        Movie_SetRangeAfterRound(roundFirst.frames[task->movie], roundLast.frames[task->movie], ANIM_FOREVER);
        task->state++;
        /* and on */
    case SCENE_END_MOVIE_WAIT:
        if (Movie_IsRoundDone() != 0) {
            task->state = SCENE_NEW_APPEARS;
        }
        return;
    case SCENE_NEW_APPEARS:
        task->timer++;
        brightness = ALL_WHITE - task->timer;
        Palette_SetBrightnessMain(task->newPalette * 256 + COLORS_OBJ_EXT, 0x100, brightness);
        Palette_MarkChangedMain();
        if (brightness > 0) {
            return;
        }
        task->timer = 0;
        task->state++;
        return;
    case SCENE_NEW_APPEARS_DONE:
        task->state = SCENE_LAST_TEXTS;
        return;
    case SCENE_LAST_TEXTS:
        Sound_PlayEffect(SOUND_SLIDING_TEXT);
        if (task->degenerate) {
            task->upperText =
                SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_DEGENERATED_STAGE, task->newSpecies), 256, 0, 8, -256, 1);
            task->lowerText =
                SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_DEGENERATED_NAME, task->newSpecies), 0, 172, 248, 512, 1);
        } else {
            task->upperText = SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_STAGE, task->newSpecies), 256, 0, 8, -256, 1);
            task->lowerText =
                SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_NEW_NAME, task->newSpecies), 0, 172, 248, 512, 1);
        }
        task->state++;
        return;
    case SCENE_LAST_TEXTS_WAIT:
        if (SlidingText_IsDone(task->upperText) == 0) {
            return;
        }
        if (SlidingText_IsDone(task->lowerText) != 0) {
            task->state = SCENE_TRAIT_TEXT;
        }
        return;
    case SCENE_TRAIT_TEXT:
        Sound_PlayEffect(SOUND_SLIDING_TEXT);
        if (task->degenerate) {
            task->upperText =
                SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_DEGENERATED_TRAIT, NO_SPECIES), 256, 0, 8, -256, 1);
        } else {
            task->upperText = SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_NEW_TRAIT, NO_SPECIES), 256, 0, 8, -256, 1);
        }
        task->state++;
        return;
    case SCENE_TRAIT_TEXT_WAIT:
        if (SlidingText_IsDone(task->upperText) != 0) {
            task->state = SCENE_FADE_OUT;
        }
        return;
    case SCENE_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeOutMain(COLORS_BG_EXT, 0x7fd, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, 0x7fd, 0, 0, 4);
        task->state++;
        return;
    case SCENE_FREE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        BattleSprite_Delete(0, BATTLE_SPRITE_MAIN);
        BattleSprite_Delete(1, BATTLE_SPRITE_MAIN);
        Sprite_DeleteMain(0);
        Sprite_DeleteMain(1);
        Sprite_DeleteMain(2);
        SlidingText_ReleaseFont();
        Movie_Stop();
        task->state = SCENE_END;
        task->timer = 0;
        return;
    case SCENE_END:
        task->timer++;
        if (task->timer <= 4) {
            return;
        }
        Sound_PlayMusic(MUSIC_MENU);
        Task_End(task);
        BattleSprite_End();
        return;
    }
}

/* 0x02078638 */
u8 DigivolveScene_IsOver(void)
{
    return sDigivolveScenes.digivolveTask == NULL;
}

/* 0x02078658 what other files call */
void Digiconvert_Start(s32 species)
{
    Digiconvert_Open(species);
}

/* 0x02078664 starts the scene in which a Digimon of this species is made from Scan Data; nothing if it runs already */
void Digiconvert_Open(s32 species)
{
    ConvertTask *task;
    ConvertWork *work;
    u32 used;

    if (sDigivolveScenes.convertTask != NULL) {
        return;
    }
    SlidingText_Init();
    Screen_SetMode(7);
    task = Task_Create(Digiconvert_Task, TASK_PRIORITY);
    task->onEnd = Digiconvert_OnEnd;
    sDigivolveScenes.convertTaskId = Task_GetId(task);
    sDigivolveScenes.convertTask = task;
    sDigivolveScenes.newDigimonId = 0;
    work = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(ConvertWork), 4);
    if (work != NULL) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    task->work = work;
    memset(work, 0, sizeof(ConvertWork));
    task->state = SCENE_SET_UP;
    task->timer = 0;
    task->wait = 0;
    task->oldPalette = 0;
    task->newPalette = 1;
    task->species = species;
    task->picture = Species_GetBattleSprite(species);
    task->windows[0] = NO_WINDOW;
    task->windows[1] = NO_WINDOW;
    task->windows[2] = NO_WINDOW;
    switch (Species_GetStage(species)) {
    case STAGE_IN_TRAINING:
        task->movie = 4;
        break;
    case STAGE_ROOKIE:
        task->movie = 0;
        break;
    case STAGE_CHAMPION:
        task->movie = 1;
        break;
    case STAGE_ULTIMATE:
    case 5:
        task->movie = 2;
        break;
    case STAGE_MEGA:
        task->movie = 3;
        break;
    }
    Window_SetLayersSub(0, 1);
    Digiconvert_LoadBackground(task);
    Digiconvert_LoadPanelGraphic();
    Digiconvert_LoadFonts();
}

/* 0x020787EC called when the task ends */
void Digiconvert_OnEnd(void)
{
    sDigivolveScenes.convertTaskId = NO_TASK;
    sDigivolveScenes.convertTask = NULL;
}

/* 0x02078808 takes everything of the scene down, but not the task */
void Digiconvert_Free(ConvertTask *task)
{
    ConvertWork *work;

    PaletteCycle_StopSub(task->paletteCycle);
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_End();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    SlidingText_ReleaseFont();
    Movie_Stop();
    Digiconvert_ClosePanels();
    if (task->windows[0] != NO_WINDOW) {
        Window_Close(task->windows[0]);
        task->windows[0] = NO_WINDOW;
    }
    if (task->windows[1] != NO_WINDOW) {
        Window_Close(task->windows[1]);
        task->windows[1] = NO_WINDOW;
    }
    if (task->windows[2] != NO_WINDOW) {
        Window_Close(task->windows[2]);
        task->windows[2] = NO_WINDOW;
    }
    Digiconvert_ReleasePanelGraphic();
    Digiconvert_ReleaseFonts();
    Digiconvert_FreeBackground(task);
    work = task->work;
    if (work != NULL) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, work);
}

/* 0x020788B8 loads the background of the sub screen */
void Digiconvert_LoadBackground(ConvertTask *task)
{
    char *const *files = Background_GetFiles(BACKGROUND_PATTERN);

    task->work->background.paletteFile = File_LoadPalette(&task->work->background.palette, files[0]);
    task->work->background.charFile = File_LoadChars(&task->work->background.chars, files[1]);
    task->work->background.screenFile = File_LoadScreen(&task->work->background.screen, files[2]);
}

/* 0x02078918 */
void Digiconvert_FreeBackground(ConvertTask *task)
{
    void *file;

    file = task->work->background.paletteFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->work->background.paletteFile = 0;
    }
    file = task->work->background.charFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->work->background.charFile = 0;
    }
    file = task->work->background.screenFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->work->background.screenFile = 0;
    }
}

/* 0x020789C4 copies the background to layer 3 of the sub screen, lets its colours turn and puts all layers at 0, 0 */
void Digiconvert_ShowBackground(ConvertTask *task)
{
    VramRequest request = {0};
    ScreenCopy copy = {0};
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;

    chars = task->work->background.chars;
    request.src = chars->data;
    request.dst = G2S_GetBG3CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = task->work->background.palette;
    Palette_LoadSub(COLORS_BG, (u16)(Palette_GetSize(task->work->background.paletteFile, palette) >> 1), palette->data);
    task->paletteCycle = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
    screen = task->work->background.screen;
    copy.bg = 3;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 32;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenSub(&copy);

    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
}

/* 0x02078B5C the frames of the windows */
void Digiconvert_LoadPanelGraphic(void)
{
    PanelGraphic_LoadSub(0, 2);
}

/* 0x02078B70 */
void Digiconvert_ReleasePanelGraphic(void)
{
    PanelGraphic_ReleaseSub();
}

/* 0x02078B7C */
void Digiconvert_LoadFonts(void)
{
    Font_LoadSub(FONT_00, 1, 14);
    Font_LoadSub(FONT_DG, 2, 14);
    Font_LoadSub(FONT_S, 3, 14);
    Font_LoadSub(FONT_S2, 4, 14);
}

/* 0x02078BC4 */
void Digiconvert_ReleaseFonts(void)
{
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
}

/* 0x02078BEC opens the panels with a new Digimon of the species, growth curve and personality still unknown */
void Digiconvert_OpenPanels(ConvertTask *task)
{
    ProfilePanelSetup profile;
    StatusPanelSetup status;

    Digimon_Init(task->species, &task->work->digimon);
    task->work->digimon.expCurve = NOT_KNOWN;
    task->work->digimon.personality = NOT_KNOWN;
    profile.digimon = &task->work->digimon;
    profile.window = task->windows[0];
    profile.x = 1;
    profile.y = 1;
    profile.labelPalette = 0;
    profile.elementPalette = 1;
    profile.friendshipPalette = 2;
    profile.unreadPalette = 5;
    profile.textColors[0] = 0;
    profile.textColors[1] = 0;
    profile.textColors[2] = 0;
    profile.textColors[3] = 0;
    profile.textColors[4] = 0;
    profile.priority = 0;
    profile.bg = 0;
    profile.tile = 1;
    profile.font = FONT_00;
    profile.flags = DRAW_SUB | DRAW_RIGHT;
    ProfilePanel_Open(0, &profile);

    MI_CpuFill8(&status, 0, sizeof(StatusPanelSetup));
    status.digimon = &task->work->digimon;
    status.window = task->windows[1];
    status.x = 1;
    status.y = 5;
    status.nameX = 1;
    status.nameY = 1;
    status.labelPalette = 3;
    status.hpLabelPalette = 4;
    status.iconPalette = 5;
    status.gaugePalette = 6;
    status.bg = 0;
    status.tile = 122;
    status.font = FONT_00;
    status.flags = DRAW_SUB;
    status.priority = 1;
    status.showBonuses = 0;
    StatusPanel_Open(0, &status);
}

/* 0x02078D18 makes the Digimon: values out of the Scan Data, a place in the save data, the species counts as owned; then both
 * panels show it. The copy keeps the id that Digimon_Create has given. */
void Digiconvert_CreateDigimon(ConvertTask *task)
{
    DigimonData *digimon;

    Digimon_InitFromScanData(&task->work->digimon, task->species);
    digimon = Digimon_GetByIndex(Digimon_Create(task->species));
    sDigivolveScenes.newDigimonId = digimon->id;
    MI_CpuCopy8(&task->work->digimon, digimon, sizeof(DigimonData));
    digimon->id = sDigivolveScenes.newDigimonId;
    Species_SetOwned(task->species);
    ProfilePanel_SetDigimon(0, &task->work->digimon);
    ProfilePanel_SetTextColors(0, 0, 0, 0, 0, 0);
    StatusPanel_SetDigimon(0, &task->work->digimon);
}

/* 0x02078DC0 */
void Digiconvert_ClosePanels(void)
{
    ProfilePanel_DeleteSprites(0);
    ProfilePanel_Close(0);
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
}

/* 0x02078DE8 makes the sprites 0 to 3 of the sub screen: the Scan Data in three digits and % behind them */
void Digiconvert_ShowScanData(s32 species, s32 x, s32 y)
{
    SpeciesCount *count;
    s32 scanData;

    count = SpeciesCount_Get(species);
    scanData = count->scanData;
    Sprite_CreateAtSub(IMAGE_DIGITS, x, y, 6, 0, 0);
    Sprite_CreateAtSub(IMAGE_DIGITS, x + 22, y, 6, 0, 1);
    Sprite_CreateAtSub(IMAGE_DIGITS, x + 44, y, 6, 0, 2);
    Sprite_CreateAtSub(IMAGE_PERCENT, x + 66, y, 6, 0, 3);
    Sprite_SetAnimSub(2, (s8)(scanData % 10), ANIM_FOREVER);
    Sprite_SetAnimSub(1, (s8)((scanData % 100) / 10), ANIM_FOREVER);
    Sprite_SetAnimSub(0, (s8)((scanData % 1000) / 100), ANIM_FOREVER);
}

/* 0x02078F60 takes 1 % of the Scan Data away, down to 0, and shows the rest */
void Digiconvert_LowerScanData(s32 species)
{
    SpeciesCount *count;
    s32 scanData;

    count = SpeciesCount_Get(species);
    scanData = count->scanData - 1;
    if (scanData < 0) {
        scanData = 0;
    }
    count->scanData = scanData;
    Sprite_SetAnimSub(2, (s8)(scanData % 10), ANIM_FOREVER);
    Sprite_SetAnimSub(1, (s8)((scanData % 100) / 10), ANIM_FOREVER);
    Sprite_SetAnimSub(0, (s8)((scanData % 1000) / 100), ANIM_FOREVER);
}

/* 0x02079058 */
void Digiconvert_ClearScanData(s32 species)
{
    SpeciesCount *count = SpeciesCount_Get(species);

    count->scanData = 0;
}

/* 0x02079078 the task. Main screen: as DigivolveScene_Task, with a sprite in place of the old Digimon. Sub screen: profile,
 * status and Scan Data; at the end the Scan Data is used up and the panels show the new Digimon. The Digimon is made while the
 * Scan Data is running down, so its values come from what is left by then. */
void Digiconvert_Task(void)
{
    MovieFrames roundFirst = {0};
    MovieFrames roundLast = {29, 29, 29, 29, 29};
    MovieFrames changeFirst = {30, 30, 30, 30, 30};
    MovieFrames changeLast = {0xffff, 0xffff, 0xffff, 0xffff, 0xffff};      /* to the end */
    ConvertTask *task;
    s16 brightness;
    PictureOffset *offset;

    task = Task_GetCurrent();
    switch (task->state) {
    case SCENE_SET_UP:
        Sound_PlayMusic(MUSIC_CHANGE);
        Digiconvert_ShowBackground(task);
        task->windows[0] = PanelWindow_Open(2, WINDOW_SUB, 16, 7);
        task->windows[1] = PanelWindow_Open(0, WINDOW_SUB, 1, 7);
        task->windows[2] = PanelWindow_Open(15, WINDOW_SUB, 6, 0);
        Digiconvert_ShowScanData(task->species, 80, 16);
        Digiconvert_OpenPanels(task);
        Movie_Play(task->movie, roundFirst.frames[task->movie], roundLast.frames[task->movie], ANIM_FOREVER);
        BattleSprite_Start(0x200, -1);
        task->oldSprite = Sprite_CreateMain(0xdd, 128, 86, 0, 0);
        task->oldSpriteObject = Sprite_GetMain(0);
        Sprite_AddFlagsMain(task->oldSprite, SPRITE_HIDDEN);
        offset = BattlePicture_GetOffset(task->picture);
        BattleSprite_Create(task->picture, offset->x + PICTURE_X, offset->y + PICTURE_Y, task->newPalette, 1, 1, 0, 0,
                            BATTLE_SPRITE_MAIN);
        task->newSprite = BattleSprite_Get(1, BATTLE_SPRITE_MAIN);
        SlidingText_LoadFont(5, 15);
        Palette_FadeInMain(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeInMain(COLORS_BG_EXT, 0x7fd, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ_EXT, 0x7fd, 0, 0, 4);
        Palette_FadeInSub(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeInSub(COLORS_BG_EXT, 0x7fd, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ_EXT, 0x7fd, 0, 0, 4);
        task->state++;
        return;
    case SCENE_FADE_IN:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        task->wait++;
        if (task->wait < SCENE_WAIT_FRAMES) {
            return;
        }
        task->wait = 0;
        task->state = SCENE_SHOW_OLD;
        return;
    case SCENE_SHOW_OLD:
        Sprite_ClearFlagsMain(task->oldSprite, SPRITE_HIDDEN);
        Palette_SetBrightnessMain(task->oldPalette * 16 + COLORS_OBJ, 16, ALL_WHITE);
        Palette_MarkChangedMain();
        task->state++;
        return;
    case SCENE_SHOW_OLD_DONE:
        task->timer = 0;
        task->state = SCENE_OLD_APPEARS;
        return;
    case SCENE_OLD_APPEARS:
        task->timer++;
        brightness = ALL_WHITE - task->timer / 2;
        Palette_SetBrightnessMain(task->oldPalette * 16 + COLORS_OBJ, 16, brightness);
        Palette_MarkChangedMain();
        if (brightness > 0) {
            return;
        }
        task->timer = 0;
        task->state++;
        return;
    case SCENE_OLD_APPEARS_DONE:
        task->state = SCENE_FIRST_TEXT;
        return;
    case SCENE_FIRST_TEXT:
        Sound_PlayEffect(SOUND_SLIDING_TEXT);
        task->upperText = SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_CONVERT, NO_SPECIES), 256, 0, 8, -256, 0);
        task->state++;
        return;
    case SCENE_FIRST_TEXT_WAIT:
        if (SlidingText_IsDone(task->upperText) == 0) {
            return;
        }
        task->state++;
        return;
    case SCENE_FIRST_TEXT_DONE:
        task->state = SCENE_START_WHITE;
        return;
    case SCENE_START_WHITE:
        task->timer = 0;
        task->state++;
        return;
    case SCENE_TO_WHITE:
        task->timer++;
        brightness = task->timer / 3;
        Palette_SetBrightnessMain(task->oldPalette * 16 + COLORS_OBJ, 16, brightness);
        Palette_SetBrightnessMain(COLORS_BG_EXT, 0x100, brightness);
        Palette_MarkChangedMain();
        if (brightness < ALL_WHITE) {
            return;
        }
        task->timer = 0;
        task->state++;
        return;
    case SCENE_CHANGE_MOVIE:
        Movie_SetNextRange(changeFirst.frames[task->movie], changeLast.frames[task->movie], ANIM_FOREVER);
        task->wait = 0;
        task->state++;
        /* and on */
    case SCENE_CHANGE_MOVIE_WAIT:
        task->wait++;
        if (task->wait < 4) {
            return;
        }
        task->wait = 0;
        task->state = SCENE_HIDE_OLD;
        return;
    case SCENE_HIDE_OLD:
        Sprite_AddFlagsMain(task->oldSprite, SPRITE_HIDDEN);
        task->state++;
        return;
    case SCENE_SHOW_NEW:
        BattleSprite_ClearFlags(1, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
        Palette_SetBrightnessMain(task->newPalette * 256 + COLORS_OBJ_EXT, 0x100, ALL_WHITE);
        Palette_MarkChangedMain();
        task->state++;
        return;
    case SCENE_SHOW_NEW_DONE:
        task->timer = 0;
        task->state = SCENE_MOVIE_APPEARS;
        return;
    case SCENE_MOVIE_APPEARS:
        task->timer++;
        brightness = ALL_WHITE - task->timer;
        Palette_SetBrightnessMain(COLORS_BG_EXT, 0x100, brightness);
        Palette_MarkChangedMain();
        if (brightness > 0) {
            return;
        }
        task->timer = 0;
        task->state++;
        return;
    case SCENE_MOVIE_APPEARS_DONE:
        task->state++;
        return;
    case SCENE_END_MOVIE:
        Movie_SetRangeAfterRound(roundFirst.frames[task->movie], roundLast.frames[task->movie], ANIM_FOREVER);
        task->state++;
        /* and on */
    case SCENE_END_MOVIE_WAIT:
        if (Movie_IsRoundDone() != 0) {
            task->state = SCENE_NEW_APPEARS;
        }
        return;
    case SCENE_NEW_APPEARS:
        task->timer++;
        brightness = ALL_WHITE - task->timer;
        Palette_SetBrightnessMain(task->newPalette * 256 + COLORS_OBJ_EXT, 0x100, brightness);
        Palette_MarkChangedMain();
        if (brightness > 0) {
            return;
        }
        task->timer = 0;
        task->state++;
        return;
    case SCENE_NEW_APPEARS_DONE:
        task->state = SCENE_LAST_TEXTS;
        return;
    case SCENE_LAST_TEXTS:
        Sound_PlayEffect(SOUND_SLIDING_TEXT);
        task->upperText = SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_CONVERT_STAGE, task->species), 256, 0, 8, -256, 1);
        task->lowerText = SlidingText_Start(DigivolveScene_GetMessage(MESSAGE_BORN, task->species), 0, 172, 248, 512, 1);
        task->state++;
        return;
    case SCENE_LAST_TEXTS_WAIT:
        if (SlidingText_IsDone(task->upperText) == 0) {
            return;
        }
        if (SlidingText_IsDone(task->lowerText) != 0) {
            task->state = CONVERT_TO_WHITE_1;
        }
        return;
    case CONVERT_TO_WHITE_1:
        Digiconvert_LowerScanData(task->species);
        Palette_FadeOutSub(COLORS_BG, 0x100, 0xffff, 0, 16);
        Palette_FadeOutSub(COLORS_OBJ, 0x100, 0xffff, 0, 16);
        Palette_FadeOutSub(COLORS_BG_EXT, 0x7fd, 0xffff, 0, 16);
        Palette_FadeOutSub(COLORS_OBJ_EXT, 0x7fd, 0xffff, 0, 16);
        task->state++;
        return;
    case CONVERT_FROM_WHITE_1:
        Digiconvert_LowerScanData(task->species);
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        Palette_FadeInSub(COLORS_BG, 0x100, 0xffff, 0, 16);
        Palette_FadeInSub(COLORS_OBJ, 0x100, 0xffff, 0, 16);
        Palette_FadeInSub(COLORS_BG_EXT, 0x7fd, 0xffff, 0, 16);
        Palette_FadeInSub(COLORS_OBJ_EXT, 0x7fd, 0xffff, 0, 16);
        task->state++;
        return;
    case CONVERT_TO_WHITE_2:
        Digiconvert_LowerScanData(task->species);
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        Palette_FadeOutSub(COLORS_BG, 0x100, 0xffff, 0, 16);
        Palette_FadeOutSub(COLORS_OBJ, 0x100, 0xffff, 0, 16);
        Palette_FadeOutSub(COLORS_BG_EXT, 0x7fd, 0xffff, 0, 16);
        Palette_FadeOutSub(COLORS_OBJ_EXT, 0x7fd, 0xffff, 0, 16);
        task->state++;
        return;
    case CONVERT_FROM_WHITE_2:
        Digiconvert_LowerScanData(task->species);
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        Palette_FadeInSub(COLORS_BG, 0x100, 0xffff, 0, 16);
        Palette_FadeInSub(COLORS_OBJ, 0x100, 0xffff, 0, 16);
        Palette_FadeInSub(COLORS_BG_EXT, 0x7fd, 0xffff, 0, 16);
        Palette_FadeInSub(COLORS_OBJ_EXT, 0x7fd, 0xffff, 0, 16);
        task->state++;
        return;
    case CONVERT_TO_WHITE_3:
        Digiconvert_LowerScanData(task->species);
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        Palette_FadeOutSub(COLORS_BG, 0x100, 0xffff, 0, 1);
        Palette_FadeOutSub(COLORS_OBJ, 0x100, 0xffff, 0, 1);
        Palette_FadeOutSub(COLORS_BG_EXT, 0x7fd, 0xffff, 0, 1);
        Palette_FadeOutSub(COLORS_OBJ_EXT, 0x7fd, 0xffff, 0, 1);
        task->state++;
        return;
    case CONVERT_CREATE_DIGIMON:
        Digiconvert_LowerScanData(task->species);
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        if (task->timer++ < 0) {        /* never */
            return;
        }
        Digiconvert_CreateDigimon(task);
        Digiconvert_ClearScanData(task->species);
        Digiconvert_LowerScanData(task->species);
        task->timer = 0;
        task->state++;
        return;
    case CONVERT_FROM_WHITE_3:
        Palette_FadeInSub(COLORS_BG, 0x100, 0xffff, 0, 2);
        Palette_FadeInSub(COLORS_OBJ, 0x100, 0xffff, 0, 2);
        Palette_FadeInSub(COLORS_BG_EXT, 0x7fd, 0xffff, 0, 2);
        Palette_FadeInSub(COLORS_OBJ_EXT, 0x7fd, 0xffff, 0, 2);
        task->state++;
        return;
    case CONVERT_FROM_WHITE_3_WAIT:
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        task->state++;
        return;
    case CONVERT_WAIT_KEY:
        if (Keys_Pressed() & KEY_A) {
            task->state = SCENE_FADE_OUT;
        }
        return;
    case SCENE_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeOutMain(COLORS_BG_EXT, 0x7fd, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, 0x7fd, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG_EXT, 0x7fd, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, 0x7fd, 0, 0, 4);
        task->state++;
        return;
    case SCENE_FREE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        Digiconvert_Free(task);
        task->state = SCENE_END;
        task->timer = 0;
        return;
    case SCENE_END:
        task->timer++;
        if (task->timer <= 4) {
            return;
        }
        Sound_PlayMusic(MUSIC_MENU);
        Task_End(task);
        return;
    }
}

/* 0x02079F30 the id of the new Digimon, 0 as long as the scene runs */
u32 Digiconvert_GetNewDigimonId(void)
{
    return sDigivolveScenes.convertTask != NULL ? 0 : sDigivolveScenes.newDigimonId;
}

/* 0x02079F4C a message of the scenes with its names: insert 0 = the species, insert 1 = its stage. Ten places for each kind:
 * 0 digivolved, 10 degenerated, 20 Digiconvert */
u16 *DigivolveScene_GetMessage(s32 message, s32 species)
{
    u16 textIds[MESSAGE_COUNT] = {
        27, 28, 29, 30, 0, 0, 0, 0, 0, 0,
        31, 32, 33, 34, 0, 0, 0, 0, 0, 0,
        35, 36, 37, 0, 0, 0, 0, 0, 0, 0
    };
    u16 *text = Help_GetText(textIds[message]);

    if (species != NO_SPECIES) {
        TextInsert_SetText(0, Species_GetName(species));
        TextInsert_SetText(1, Stage_GetName(Species_GetStage(species)));
    }
    return Text_Expand(text);
}

/* 0x02079FF0 frees all places for sliding texts, before the first one */
void SlidingText_Init(void)
{
    s32 i;

    for (i = 0; i < SLIDING_TEXTS; i++) {
        sSlidingTextTasks[i] = NO_TASK;
    }
}

/* 0x0207A014 loads the font of the sliding texts with its colours into a palette of the sprites (0 to 15) */
void SlidingText_LoadFont(s32 slot, s32 palette)
{
    Font_LoadMain(FONT_B01, slot, palette + 16);
    sDigivolveScenes.textPalette = palette;
}

/* 0x0207A03C */
void SlidingText_ReleaseFont(void)
{
    Font_ReleaseMain(FONT_B01);
}

/* 0x0207A04C lets a text slide from startX to goalX, ever slower, and after a wait on to endX, ever faster. To the left goalX and
 * endX are places of its left edge, to the right those of its right edge. waitKey: 1 = it waits for A, 0 = for a second. Answers
 * the id of its task, NO_TASK if four texts are on their way already. */
s32 SlidingText_Start(u16 *letters, s32 startX, s16 y, s32 goalX, s16 endX, u8 waitKey)
{
    s32 slot;
    SlidingTextTask *task;
    s32 distance;
    SpriteText *spriteText;
    s32 speed;
    Split32 step;
    Split32 way;
    Split32 placeY;
    s32 pixels;

    for (slot = 0; slot < SLIDING_TEXTS; slot++) {
        if (sSlidingTextTasks[slot] == NO_TASK) {
            break;
        }
    }
    if (slot == SLIDING_TEXTS) {
        return NO_TASK;
    }
    task = Task_Create(SlidingText_Task, TASK_PRIORITY);
    sSlidingTextTasks[slot] = Task_GetId(task);
    task->spriteText = SpriteText_CreateMain(letters, startX, startX, sDigivolveScenes.textPalette, 0, 0, FONT_B01, 0);
    task->x.w = 0;
    task->x.h.hi = startX;
    distance = goalX - startX;
    task->y = y;
    task->goalX = goalX;
    task->endX = endX;
    if (distance < 0) {
        distance *= -1;
        task->toLeft = 1;
    } else {
        task->toLeft = 0;
    }
    if (task->toLeft == 0) {
        spriteText = Task_GetById(task->spriteText);
        task->x.h.hi -= spriteText->width;
        task->goalX -= spriteText->width;
        task->endX -= spriteText->width;
        placeY.w = 0;
        placeY.h.hi = y;
        SpriteText_SetPosition(task->spriteText, task->x, placeY);
    }
    /* Which speed is needed to stand still at the goal? The start is moved so that the way fits exactly. */
    way.w = 0;
    for (speed = 0; speed >= -30000; speed--) {
        step.w = 0;
        step.h.hi = speed * speed;
        way.w += step.w / 16;
        pixels = way.h.hi;
        if (distance <= pixels) {
            if (task->toLeft != 0) {
                pixels = -pixels;
            } else {
                pixels += spriteText->width;
            }
            task->x.h.hi = goalX - pixels;
            break;
        }
    }
    task->speed = speed;
    task->waitKey = waitKey;
    task->timer = 0;
    return sSlidingTextTasks[slot];
}

/* 0x0207A22C takes a sliding text away; nothing if it is gone already */
void SlidingText_Delete(s32 id)
{
    s32 slot = SlidingText_Find(id);

    if (slot == -1) {
        return;
    }
    SpriteText_DeleteMain(((SlidingTextTask *)Task_GetById(id))->spriteText);
    Task_EndById(id);
    sSlidingTextTasks[slot] = NO_TASK;
}

/* 0x0207A274 */
u8 SlidingText_IsDone(s32 id)
{
    return SlidingText_Find(id) == -1;
}

/* 0x0207A294 the place of a sliding text, -1 = it does not run */
s32 SlidingText_Find(s32 id)
{
    s32 i;

    for (i = 0; i < SLIDING_TEXTS; i++) {
        if (id == sSlidingTextTasks[i]) {
            return i;
        }
    }
    return -1;
}

/* 0x0207A2C4 the task of one sliding text */
void SlidingText_Task(void)
{
    SlidingTextTask *task;
    Split32 stepIn;
    Split32 placeY;
    Split32 stepOut;
    s32 step;

    task = Task_GetCurrent();
    placeY.w = 0;
    switch (task->state) {
    case SLIDE_IN:
        stepIn.w = 0;
        stepIn.h.hi = task->speed * task->speed;
        if (task->toLeft != 0) {
            step = -(stepIn.w / 16);
        } else {
            step = stepIn.w / 16;
        }
        task->x.w += step;
        if (task->speed == 0 && task->toLeft != 0) {
            task->state++;
        } else if (task->speed == 0 && task->toLeft == 0) {
            task->state++;
        }
        placeY.h.hi = task->y;
        SpriteText_SetPosition(task->spriteText, task->x, placeY);
        task->speed++;
        return;
    case SLIDE_WAIT:
        if (task->waitKey != 0) {
            if ((Keys_Pressed() & KEY_A) == 0) {
                return;
            }
            task->state++;
            return;
        }
        if (task->timer++ >= SLIDE_WAIT_FRAMES) {
            task->timer = 0;
            task->state++;
        }
        return;
    case SLIDE_OUT:
        stepOut.w = 0;
        stepOut.h.hi = task->speed * task->speed;
        if (task->toLeft != 0) {
            step = -(stepOut.w / 16);
        } else {
            step = stepOut.w / 16;
        }
        task->x.w += step;
        if (task->toLeft != 0 && task->x.h.hi <= task->endX) {
            task->x.h.hi = task->endX;
            task->state++;
        } else if (task->toLeft == 0 && task->x.h.hi >= task->endX) {
            task->x.h.hi = task->endX;
            task->state++;
        }
        placeY.h.hi = task->y;
        SpriteText_SetPosition(task->spriteText, task->x, placeY);
        task->speed++;
        return;
    case SLIDE_END:
        if (task->timer++ < SLIDE_WAIT_FRAMES) {
            return;
        }
        SlidingText_Delete(Task_GetId(task));
        return;
    }
}
