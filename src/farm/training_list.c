/* ov06 0x02295660-0x02296218, 15 functions. Tables at 0x02297ED0 and 0x0229897C-0x02298A20, variable at 0x02298B60.
 * Two things of the training by hand.
 * TrainingList_: the list "Choose Training Pen": the pens stand below each other at the right edge of the sub screen, the chosen one in
 *   the middle; without pens it says so. TrainingScreen_ (training_screen.c) opens it.
 * StressGauge_: the bar with the stress that stands above every member while a pen is used (PenTraining_, pen_training.c). */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* TrainingListTask.state */
enum {
    LIST_CHOOSE = 0,
    LIST_CHOSEN = 100,
    LIST_PEN_FALLS = 110,               /* the chosen pen goes to the middle of the screen */
    LIST_EMPTY = 1000,
    LIST_EMPTY_TOLD = 1010
};

/* what the player does in TrainingList_Task */
enum {
    ACT_NOTHING = 0,
    ACT_CONFIRM = 1,
    ACT_CANCEL = 2
};

/* sprites, places of sTrainingListSprites; 0 to 7 are the pens */
enum {
    LIST_PENS = 8,
    LIST_BUTTON_BACK = 8,
    LIST_BAR = 9,                       /* stands at the chosen pen and blinks */
    LIST_SPRITES = 10
};

/* places in the list, pixels */
enum {
    PEN_X = 236,
    CHOSEN_PEN_X = 220,
    CHOSEN_PEN_Y = 96,
    PEN_DISTANCE = 32,
    PENS_LEFT = 204                     /* here the pen of the player drags the list */
};

enum {
    TASK_PRIORITY = 0x110,

    TEXT_NO_PENS = 0x15b,               /* system texts */
    TEXT_CHOOSE_PEN = 0x15c,

    SCRIPT_PEN = 0xe6,                  /* moves the sprite it is given: down from above, with three bounces */

    GRAPHIC_TITLE = 0x65,
    IMAGE_FRAME = 0xee,
    IMAGE_STRESS = 0xed,                /* animation 1 = MAX_STRESS */

    GAUGE_STRESS = 4,                   /* Gauge.kind: colours of the bar */
    GAUGE_STRESS_FULL = 2,
    STRESS_STEP = 20,                   /* of 100 on the bar */

    COLOR_WHITE = 0x7fff
};

/* ---- types ---- */

/* The task of the list */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 training;                       /* 0x1c: the chosen one, row of the table of trainings, -1 = cancelled */
    s32 *trainings;                     /* 0x20 */
    s32 count;                          /* 0x24 */
    s32 state;                          /* 0x28: LIST_CHOOSE... */
    s32 isEmpty;                        /* 0x2c */
    s8 graphic;                         /* 0x30: of the title */
    u8 window;
    u8 pad32[2];
    s32 sprites;                        /* 0x34: sprite group */
    s32 blink;                          /* 0x38: palette effect */
    s32 cursor;                         /* 0x3c: place in trainings */
    u8 script;                          /* 0x40: thread of SCRIPT_PEN */
    u8 pad41;
    s16 dragX;                          /* 0x42: where the pen touched the screen, or was when the list moved last */
    s16 dragY;
    s16 touchX;                         /* 0x46: where it is */
    s16 touchY;
} TrainingListTask;

/* A text with one letter */
typedef struct {
    u16 letter;
    u16 end;
} ShortText;

/* a Gauge, up to its place */
typedef struct {
    u8 kind;
    u8 bg;
    u16 tile;
    u8 palette;
    u8 backColor;
    u8 width;
    u8 pad7;
    s32 value;
    s32 value2;
    s32 max;
    s16 objPriority;
    s16 priority;
    s16 x;
    s16 y;
} GaugeStart;

/* The task of a stress gauge */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 unused1c;                       /* 0x1c: only set to 0 */
    s32 character;                      /* 0x20: the member on the farm map */
    s32 digimonId;                      /* 0x24 */
    DigimonData *digimon;               /* 0x28 */
    s32 sprite;                         /* 0x2c: IMAGE_STRESS */
    GaugeStart gauge;                   /* 0x30: a Gauge, longer than this */
} StressGaugeTask;
/* A Sprite: the whole pixels of its place, and its animation */
typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
    u8 pad8[0x28];
    u8 anim;                            /* 0x30 */
} SpriteView;

/* A number with 16 bits behind the point */
typedef struct {
    s16 fraction;
    s16 pixel;
} Fixed;

/* ---- functions of this file (the others stand in the shared headers) ---- */

TrainingListTask *TrainingList_GetTask(void);
void TrainingList_Init(TrainingListTask *task);
void TrainingList_End(void);
s32 TrainingList_MoveTo(TrainingListTask *task, s32 cursor, s32 atOnce);
void TrainingList_HideOthers(TrainingListTask *task);
void StressGauge_Init(StressGaugeTask *task);

/* ---- tables and variables ---- */

/* 0x02297ED0 drawn over the name of the pen */
const ShortText sTrainingNoName = { LETTER_SPACE, LETTER_END };
/* 0x0229897C TrainingListTask.training, kept after the end of the task */
s32 sTrainingListChoice = -1;
/* 0x02298980 TrainingList_Init sets the images of the pens */
SpriteEntry sTrainingListSprites[LIST_SPRITES] = {
    { 293, PEN_X, 96, 3, 0, 0, 2, 0, 1, 0 },
    { 294, PEN_X, 128, 4, 0, 0, 2, 0, 1, 0 },
    { 295, PEN_X, 160, 5, 0, 0, 2, 0, 1, 0 },
    { 296, PEN_X, 192, 6, 0, 0, 2, 0, 1, 0 },
    { 297, PEN_X, 224, 7, 0, 0, 2, 0, 1, 0 },
    { 298, PEN_X, 256, 8, 0, 0, 2, 0, 1, 0 },
    { 299, PEN_X, 288, 9, 0, 0, 2, 0, 1, 0 },
    { 300, PEN_X, 320, 10, 0, 0, 2, 0, 1, 0 },
    { IMAGE_BACK, 16, 192, 11, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { IMAGE_FRAME, CHOSEN_PEN_X, CHOSEN_PEN_Y, 12, 0, 1, 2, 0, ANIM_FOREVER, 0 }
};
/* 0x02298B60 0 = no list */
s32 sTrainingListTaskId;

/* ---- functions of the list ---- */

/* 0x02295660 the task of the list, 0 if there is none */
TrainingListTask *TrainingList_GetTask(void)
{
    if (sTrainingListTaskId == 0) {
        return 0;
    }
    return Task_GetById(sTrainingListTaskId);
}

/* 0x02295684 opens the list. training: the one that is chosen first; trainings: count rows of the table of trainings, up to eight. A
 * wrong number among them: nothing is opened */
void TrainingList_Open(s32 training, s32 *trainings, s32 count)
{
    TrainingListTask *task;
    s32 i;

    for (i = 0; i < count; i++) {
        if (trainings[i] < 0 || trainings[i] >= TRAINING_KINDS) {
            return;
        }
    }
    task = Task_Create(TrainingList_Task, TASK_PRIORITY);
    task->onEnd = TrainingList_End;
    task->training = training;
    task->trainings = trainings;
    task->count = count;
    sTrainingListChoice = task->training;
    task->state = LIST_CHOOSE;
    task->graphic = -1;
    task->window = NO_WINDOW;
    task->isEmpty = 0;
    task->sprites = -1;
    task->blink = -1;
    task->cursor = 0;
    task->script = 0;
    TrainingList_Init(task);
    sTrainingListTaskId = Task_GetId(task);
}

/* 0x02295744 1 when the list is gone */
s32 TrainingList_IsClosed(void)
{
    return sTrainingListTaskId == 0;
}

/* 0x02295760 the training under the cursor, after the end of the list the chosen one, -1 = cancelled */
s32 TrainingList_GetChoice(void)
{
    return sTrainingListChoice;
}

/* 0x02295770 title and sprites; an empty list gets none of them */
void TrainingList_Init(TrainingListTask *task)
{
    WindowDesc desc;
    s32 i;

    task->isEmpty = 0;
    if (task->count == 0) {
        task->isEmpty = 1;
    }
    if (task->isEmpty == 1) {
        task->state = LIST_EMPTY;
        return;
    }
    task->state = LIST_CHOOSE;
    task->graphic = WindowGraphic_LoadSub(GRAPHIC_TITLE, -1, 8);
    desc.flags = WINDOW_SUB;
    desc.x = 0;
    desc.y = 1;
    desc.graphic = task->graphic;
    desc.graphicX = 0;
    desc.graphicY = 8;
    desc.width = SCREEN_TILES_X;
    desc.height = 4;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 60;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->window = Window_Open(&desc);
    Window_Get(task->window);
    Window_DrawText(task->window, 1, 1, 30, 2, Text_GetSystemText(TEXT_CHOOSE_PEN), 0, FONT_B00, DRAW_CENTERED | DRAW_WHITE);

    for (i = 0; i < task->count; i++) {
        sTrainingListSprites[i].image = Training_GetPicture(task->trainings[i]);
    }
    task->sprites = SpriteGroup_Create(sTrainingListSprites, LIST_SPRITES, 0, GROUP_SCREEN_SUB);
    for (i = task->count; i < LIST_PENS; i++) {
        SpriteGroup_MoveX(task->sprites, i, 335, MOVE_AT_ONCE);
    }
    task->blink = PaletteBlink_StartSub(COLORS_OBJ + 12 * 16 + 8, 2, COLOR_WHITE, 80, 0, 1, PALETTE_ENDLESS);

    for (i = 0; i < task->count; i++) {
        if (task->training == task->trainings[i]) {
            break;
        }
    }
    if (i == task->count) {
        i = 0;
    }
    task->cursor = TrainingList_MoveTo(task, i, 1);
}

/* 0x02295980 runs when the task ends. It asks for the layers of the main screen, but clears them on the sub screen */
void TrainingList_End(void)
{
    u8 layers[2];                       /* [1] text, [0] frames */
    TrainingListTask *task = Task_GetCurrent();

    if (task->blink >= 0) {
        PaletteEffect_EndSub(task->blink);
        task->blink = -1;
    }
    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
        task->sprites = -1;
    }
    if (task->window != NO_WINDOW) {
        Window_Close(task->window);
        task->window = NO_WINDOW;
    }
    if (task->graphic >= 0) {
        Graphic_Release(task->graphic);
        task->graphic = -1;
    }
    Window_GetLayersMain(&layers[1], &layers[0]);
    Background_FillSub(layers[1], 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(layers[0], 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    sTrainingListTaskId = 0;
}

/* 0x02295A4C keys, or the pens dragged up and down at the right edge; a tap on the chosen one confirms it, and it falls onto the farm
 * map */
void TrainingList_Task(void)
{
    TrainingListTask *task = TrainingList_GetTask();
    s32 cursor;
    s32 action = ACT_NOTHING;
    s32 touched;
    s32 way;
    s32 distance;
    s32 last;

    switch (task->state) {
    case LIST_CHOOSE:
        cursor = task->cursor;
        if (Touch_IsHeld() != 0) {
            touched = SpriteGroup_FindAt(task->sprites, -1, Touch_GetX(), Touch_GetY());
            if (Touch_IsPressed() != 0) {
                task->dragX = Touch_GetX();
                task->dragY = Touch_GetY();
                if (touched == LIST_BUTTON_BACK) {
                    action = ACT_CANCEL;
                }
            }
            task->touchX = Touch_GetX();
            task->touchY = Touch_GetY();
            way = task->touchY - task->dragY;
            if (action != ACT_NOTHING || task->touchX < PENS_LEFT) {
                way = 0;
            }
            if (way >= 0) {
                distance = way;
            } else {
                distance = -way;
            }
            if (distance >= 20) {
                if (way > 0) {
                    cursor = task->cursor - 1;
                } else {
                    cursor = task->cursor + 1;
                }
            }
        } else if (Touch_IsTapped() != 0) {
            if (SpriteGroup_FindAt(task->sprites, task->cursor, Touch_GetX(), Touch_GetY()) != -1) {
                action = ACT_CONFIRM;
            }
        } else if ((Keys_Pressed() & KEY_B) != 0) {
            action = ACT_CANCEL;
        } else if ((Keys_Pressed() & KEY_A) != 0) {
            action = ACT_CONFIRM;
        } else if ((Keys_Repeated() & KEY_UP) != 0) {
            cursor = task->cursor - 1;
        } else if ((Keys_Repeated() & KEY_DOWN) != 0) {
            cursor = task->cursor + 1;
        }
        if (action == ACT_CONFIRM) {
            if (SpriteGroup_IsBusy(task->sprites, -1, GROUP_BUSY_X | GROUP_BUSY_Y) == 0) {
                Sound_PlayEffect(SOUND_CONFIRM);
                FarmMap_StopTour();
                task->state = LIST_CHOSEN;
                break;
            }
        } else if (action == ACT_CANCEL) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->training = -1;
            Task_EndById(sTrainingListTaskId);
            break;
        }
        last = task->count - 1;
        if (cursor >= last) {
            cursor = last;
        } else if (cursor <= 0) {
            cursor = 0;
        }
        if (cursor != task->cursor) {
            task->cursor = TrainingList_MoveTo(task, cursor, 0);
            task->dragX = task->touchX;
            task->dragY = task->touchY;
            Sound_PlayEffect(SOUND_CURSOR);
        }
        task->training = task->trainings[task->cursor];
        break;
    case LIST_CHOSEN:
        TrainingList_HideOthers(task);
        task->script = Script_Start(SCRIPT_PEN);
        Script_SetSpriteSub(task->script, SpriteGroup_GetSprite(task->sprites, task->cursor));
        task->state = LIST_PEN_FALLS;
        break;
    case LIST_PEN_FALLS:
        if (Script_IsRunning(task->script) != 1) {
            task->training = task->trainings[task->cursor];
            Task_EndById(sTrainingListTaskId);
        }
        break;
    case LIST_EMPTY:
        Dialog_Open(Text_GetSystemText(TEXT_NO_PENS), 1, 9, 13, DIALOG_NO_QUESTION);
        Sound_PlayEffect(SOUND_ERROR);
        task->state = LIST_EMPTY_TOLD;
        break;
    case LIST_EMPTY_TOLD:
        if (Dialog_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            task->training = -1;
            Task_EndById(sTrainingListTaskId);
        }
        break;
    }
    sTrainingListChoice = task->training;
}

/* 0x02295D88 brings a pen to the middle, a little more to the left than the others, and writes its name. atOnce: 1 = without gliding.
 * Answer: cursor */
s32 TrainingList_MoveTo(TrainingListTask *task, s32 cursor, s32 atOnce)
{
    s32 how = (atOnce != 0) ? MOVE_AT_ONCE : MOVE_HALFWAY;
    s32 i;

    for (i = 0; i < task->count; i++) {
        if (i == cursor) {
            SpriteGroup_MoveX(task->sprites, i, CHOSEN_PEN_X, how);
        } else {
            SpriteGroup_MoveX(task->sprites, i, PEN_X, how);
        }
        SpriteGroup_MoveY(task->sprites, i, (i - cursor) * PEN_DISTANCE + CHOSEN_PEN_Y, how);
    }
    Text_DrawLine(18, 12, Training_GetName(Training_GetNameNumber(task->trainings[cursor])), FONT_00, 60, DRAW_WHITE | DRAW_SUB, 9);
    return cursor;
}

/* 0x02295E64 the other pens go out to the right, the title goes up, the name goes away */
void TrainingList_HideOthers(TrainingListTask *task)
{
    ShortText noName;
    s32 i;

    noName = sTrainingNoName;
    SpriteGroup_Hide(task->sprites, LIST_BAR);
    Text_DrawLine(18, 12, &noName, FONT_00, 60, DRAW_WHITE | DRAW_SUB, 9);
    for (i = 0; i < task->count; i++) {
        if (i != task->cursor) {
            SpriteGroup_MoveX(task->sprites, i, 276, MOVE_STEPS_OF_2);
        }
    }
    Window_SlideTo(task->window, 0, -40, 0, 1);
}

/* ---- functions of the stress gauge ---- */

/* 0x02295F2C makes a bar with the stress of a Digimon at its character on the sub screen. Answer: id of its task */
s32 StressGauge_Create(s32 character, s32 digimonId)
{
    StressGaugeTask *task = Task_Create(StressGauge_Task, 0x120);

    task->onEnd = StressGauge_End;
    task->unused1c = 0;
    task->character = character;
    task->digimonId = digimonId;
    task->sprite = -1;
    task->digimon = 0;
    StressGauge_Init(task);
    return Task_GetId(task);
}

/* 0x02295F84 takes a bar away. taskId: from StressGauge_Create */
void StressGauge_Delete(s32 taskId)
{
    StressGaugeTask *task = Task_GetById(taskId);

    if (task->sprite >= 0) {
        Sprite_DeleteSub(task->sprite);
        task->sprite = -1;
    }
    Task_EndById(taskId);
}

/* 0x02295FB8 the DigimonData whose stress the bar shows */
void *StressGauge_GetDigimon(s32 taskId)
{
    StressGaugeTask *task = Task_GetById(taskId);

    return task->digimon;
}

/* 0x02295FC8 the sprite and the bar in it, which the task puts to their place */
void StressGauge_Init(StressGaugeTask *task)
{
    task->digimon = Digimon_Find(task->digimonId);
    task->sprite = Sprite_CreateSub(IMAGE_STRESS, OFF_SCREEN, OFF_SCREEN, 6, 0);
    Sprite_SetPrioritySub(task->sprite, 2);
    Sprite_SetOrderSub(task->sprite, 58);
    if (task->digimon->stress == MAX_STRESS) {
        Sprite_SetAnimSub(task->sprite, 1, 1);
    } else {
        Sprite_SetAnimSub(task->sprite, 0, 1);
    }
    if (task->digimon->stress == MAX_STRESS) {
        task->gauge.kind = GAUGE_STRESS_FULL;
    } else {
        task->gauge.kind = GAUGE_STRESS;
    }
    task->gauge.bg = BG_SPRITES;
    task->gauge.tile = TEXT_NEW_TILES;
    task->gauge.palette = 7;
    task->gauge.backColor = 0;
    task->gauge.width = 3;
    task->gauge.value = task->digimon->stress * STRESS_STEP;
    task->gauge.value2 = task->digimon->stress * STRESS_STEP;
    task->gauge.max = MAX_STRESS * STRESS_STEP;
    task->gauge.objPriority = 2;
    task->gauge.priority = 59;
    task->gauge.x = OFF_SCREEN;
    task->gauge.y = OFF_SCREEN;
    Gauge_InitSub(&task->gauge);
    Gauge_UpdateSprites(&task->gauge);
}

/* 0x022960E8 runs when the task ends */
void StressGauge_End(void)
{
    StressGaugeTask *task = Task_GetCurrent();

    Gauge_Free(&task->gauge);
    if (task->sprite >= 0) {
        Sprite_DeleteSub(task->sprite);
        task->sprite = -1;
    }
}

/* 0x02296118 lets the bar go to the stress by 1 in every frame, moves it with the character, and changes its colours when the stress is
 * full */
void StressGauge_Task(void)
{
    StressGaugeTask *task = Task_GetCurrent();
    CharacterPlace *character = Character_GetSub(task->character);
    Fixed scrollX;
    Fixed scrollY;
    SpriteView *sprite;
    s16 isFull;

    Map_GetScrollSub(&scrollX, &scrollY, 0, 0);
    task->gauge.value2 = task->digimon->stress * STRESS_STEP;
    if (task->gauge.value2 != task->gauge.value) {
        if (task->gauge.value2 > task->gauge.value) {
            task->gauge.value++;
        } else {
            task->gauge.value--;
        }
    }
    task->gauge.x = character->x - scrollX.pixel - 11;
    task->gauge.y = character->y - scrollY.pixel;
    Gauge_UpdateSprites(&task->gauge);
    sprite = Sprite_GetSub(task->sprite);
    sprite->x = character->x - scrollX.pixel;
    sprite->y = character->y - scrollY.pixel;
    isFull = (task->gauge.value2 == MAX_STRESS * STRESS_STEP);
    if (sprite->anim != isFull) {
        task->gauge.kind = (isFull == 1) ? GAUGE_STRESS_FULL : GAUGE_STRESS;
        Sprite_SetAnimSub(task->sprite, isFull, 1);
    }
}
