/* ov06 0x02293838-0x022950B4, 11 functions. Tables at 0x02297EB8, 0x02298954 and 0x02298964, variable at 0x02298B58.
 * PenTraining_: training one member of a farm with a Training Pen: the cursor on the farm map is the pen, above every member stands a
 * bar with its stress. A tap draws the result, shows it at the Digimon and in a window, and gives the Digimon what the pen brings.
 * TrainingScreen_ (training_screen.c) opens it with the pen that the player has chosen. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* PenTrainingTask.state */
enum {
    PEN_CHOOSE = 0,
    PEN_APPLY = 1,
    PEN_MARK = 2,                       /* the mark of the result stands at the Digimon */
    PEN_SHOW = 3,
    PEN_SHOWING = 4,
    PEN_SHOWN = 5,
    PEN_WAIT = 6,                       /* until the player confirms */
    PEN_CLOSE_WINDOW = 7,
    PEN_AGAIN = 8
};

/* PenShow.parts */
enum {
    SHOW_SPRITE = 1,                    /* the sprite that belongs to the training */
    SHOW_MARK = 2,
    SHOW_NUMBER = 4
};

/* PenShow.mark: animations of IMAGE_RESULT_MARK, by the result they are shown for */
enum {
    MARK_GREAT_SUCCESS = 0,
    MARK_FAILED_BADLY = 1,
    MARK_FAILED = 2
};

/* TrainingData.success.place: where the sprite stands at the Digimon */
enum {
    PLACE_FEET = 0,
    PLACE_MIDDLE = 1,
    PLACE_TOP = 2
};

enum {
    TASK_PRIORITY = 0x110,

    /* system texts */
    TEXT_RESULTS = 0x110,               /* plus TRAINING_... */
    TEXT_OBTAINED = 0x11e,              /* insert 0 = experience */
    TEXT_CHOOSE_PARTNER = 0x15d,

    SCRIPT_DIGIT = 0xe5,                /* registers: x, y, animation, frames to wait, frames to stay, image */
    SCRIPT_MARK = 0xe7,                 /* the same */

    IMAGE_DIGITS = 0x20,
    DIGIT_PLUS = 10,                    /* animations of IMAGE_DIGITS behind the ten digits */
    DIGIT_MINUS = 11,
    DIGIT_WIDTH = 11,
    IMAGE_RESULT_MARK = 0xe2,
    IMAGE_GO_ON = 0x15a,                /* arrow at the lower right corner of the window when it waits for the player */
    GRAPHIC_TITLE = 0x65,
    GRAPHIC_RESULT = 0xa0,

    SOUND_GREAT_SUCCESS = 0x15,

    TITLE_TOP_Y = 1,                    /* the title above or below the farm, in tiles, and the back button on the other side */
    TITLE_BOTTOM_Y = 19,
    BACK_X = 16,
    BACK_BOTTOM_Y = 192,
    BACK_TOP_Y = 32
};

/* ---- types ---- */

/* The place of a Window */
typedef struct WindowPlace {
    u8 pad0[0xe];
    s16 x;
    s16 y;
} WindowPlace;

/* TrainingData.success of farm_goods.c */
typedef struct SuccessShow {
    u16 sprite;
    s16 sound;
    u8 place;                           /* PLACE_... */
} SuccessShow;

/* The shape of a character of the map */
typedef struct CharacterShape {
    u8 pad0[6];
    s16 height;
} CharacterShape;

typedef struct CharacterView {
    u8 pad0[0x94];
    CharacterShape *shape;
} CharacterView;

/* What is shown for a result, filled by PenTraining_SetUpShow */
typedef struct PenShow {
    SuccessShow *successShow;
    FarmEffect *effect;                 /* 0x04 */
    u16 parts;                          /* 0x08: SHOW_... */
    u8 place;                           /* 0x0a: row of sPenResultPlaces: 1 = the window comes from below */
    u8 padb;
    u16 image;                          /* 0x0c: SHOW_SPRITE */
    s16 x;
    s16 y;
    u8 pad12[2];
    s32 sprite;                         /* 0x14 */
    s16 mark;                           /* 0x18: SHOW_MARK */
    s16 markX;
    s16 markY;
    u8 markScript;                      /* 0x1e: thread of SCRIPT_MARK */
    u8 soundWait;                       /* 0x1f: frames until SOUND_GREAT_SUCCESS, + 1; 0 = no sound */
    s32 change;                         /* 0x20: SHOW_NUMBER: by how much the value changes */
    s16 numberX;
    s16 numberY;
    u8 numberScript;                    /* 0x28: thread of the last digit */
    u8 pad29[3];
    s32 max;                            /* 0x2c: FarmEffect.max */
} PenShow;

/* The task */
typedef struct PenTrainingTask {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    void *farm;                         /* 0x1c: SaveFarm */
    s32 state;                          /* 0x20: PEN_CHOOSE... */
    s8 titleGraphic;                    /* 0x24 */
    u8 titleWindow;
    s8 titleAtBottom;                   /* 0x26: the title makes room for the cursor */
    u8 pad27;
    s8 resultGraphic;                   /* 0x28 */
    u8 resultWindow;
    s8 goOnSprite;                      /* 0x2a: number of the sprite in the window */
    u8 pad2b;
    s32 training;                       /* 0x2c: row of the table of trainings */
    s32 backButton;                     /* 0x30: sprite */
    s32 stressGauges[FARM_MEMBER_PLACES];       /* 0x34: tasks StressGauge_ */
    s32 member;                         /* 0x54: place of the chosen member */
    s32 result;                         /* 0x58: TRAINING_... */
    PenShow show;                       /* 0x5c */
    s16 cursorX;                        /* 0x8c: where the cursor was on the map */
    s16 cursorY;
} PenTrainingTask;

typedef struct ResultLayout {
    Box8 box;                           /* a line of text; its numbers are replaced before it is used */
    Rect16 rect;                        /* the frame in the picture of the window */
} ResultLayout;

/* ---- tables and variable ---- */

/* 0x02297EB8 */
const ResultLayout sPenTrainingLayout = { { 1, 1, 11, 2 }, { 0, 14, 20, 8 } };

/* 0x02298954 the result window, for a Digimon in the lower and in the upper half: hidden x, y, shown x, y; rows 2 and 3 are not used */
s8 sPenResultPlaces[4][4] = {
    { 6, -9, 6, 2 },
    { 6, 25, 6, 14 }
};

/* 0x02298964 system texts by the group of the effect: when the value rises, when it falls */
s16 sPenResultTexts[6][2] = {
    { 281, 276 }, { 282, 277 }, { 283, 278 }, { 284, 279 }, { 285, 280 }
};

/* 0x02298B58 the id of the task, 0 = no training */
s32 sPenTrainingTaskId;

/* ---- functions of this file (the others stand in the shared headers) ---- */

PenTrainingTask *PenTraining_GetTask(void);
void PenTraining_Init(PenTrainingTask *task);
void PenTraining_End(void);
s32 PenTraining_ShowMark(s32 x, s32 y, s32 mark, s32 frames);
s32 PenTraining_ShowNumber(s32 number, s32 x, s32 y);
void PenTraining_SetUpShow(PenShow *show, s32 result, s32 training, s32 member);
u16 *PenTraining_WriteNumber(s32 number, s32 digits, u16 *buf);
void PenTraining_ApplyResult(PenTrainingTask *task);

/* ---- functions ---- */

/* 0x02293838 the task, 0 if there is none */
PenTrainingTask *PenTraining_GetTask(void)
{
    if (sPenTrainingTaskId == 0) {
        return 0;
    }
    return Task_GetById(sPenTrainingTaskId);
}

/* 0x0229385C starts the training with a pen. farm: SaveFarm; training: row of the table of trainings */
void PenTraining_Open(void *farm, s32 training)
{
    s32 i;
    PenTrainingTask *task = Task_Create(PenTraining_Task, TASK_PRIORITY);

    task->onEnd = PenTraining_End;
    task->farm = farm;
    task->state = PEN_CHOOSE;
    task->titleGraphic = -1;
    task->titleWindow = NO_WINDOW;
    task->training = training;
    task->titleAtBottom = 0;
    for (i = 0; i < FARM_MEMBER_PLACES; i++) {
        task->stressGauges[i] = 0;
    }
    task->resultGraphic = -1;
    task->resultWindow = NO_WINDOW;
    task->goOnSprite = -1;
    task->backButton = -1;
    task->cursorX = -1;
    task->cursorY = -1;
    task->show.parts = 0;
    PenTraining_Init(task);
    sPenTrainingTaskId = Task_GetId(task);
}

/* 0x02293908 1 when the player has gone back */
s32 PenTraining_IsClosed(void)
{
    return sPenTrainingTaskId == 0;
}

/* 0x02293924 title, the pen as cursor, back button, the stress of every member, and the result window outside the screen */
void PenTraining_Init(PenTrainingTask *task)
{
    WindowDesc titleDesc;
    WindowDesc resultDesc;
    s32 i;
    s32 memberCount;
    s32 y;

    task->state = PEN_CHOOSE;
    task->titleAtBottom = 0;
    task->titleGraphic = WindowGraphic_LoadSub(GRAPHIC_TITLE, -1, 8);
    titleDesc.flags = WINDOW_SUB;
    titleDesc.x = 0;
    y = TITLE_TOP_Y;
    if (task->titleAtBottom != 0) {
        y = TITLE_BOTTOM_Y;
    }
    titleDesc.y = (s16)y;               /* the ROM shortens the number before it is stored */
    titleDesc.graphic = task->titleGraphic;
    titleDesc.graphicX = 0;
    titleDesc.graphicY = 8;
    titleDesc.width = SCREEN_TILES_X;
    titleDesc.height = 4;
    titleDesc.textFill = 0;
    titleDesc.frameFill = 0;
    titleDesc.textTiles = 36;
    titleDesc.frameTiles = NO_TILES;
    titleDesc.objTiles = NO_TILES;
    titleDesc.callback = 0;
    task->titleWindow = Window_Open(&titleDesc);
    Window_Get(task->titleWindow);
    Window_DrawText(task->titleWindow, 1, 1, 30, 2, Text_GetSystemText(TEXT_CHOOSE_PARTNER), 0, FONT_B00,
                    DRAW_CENTERED | DRAW_WHITE);
    FarmMap_ShowCursor(Training_GetPicture(task->training), -1, -1);
    task->backButton = Sprite_CreateSub(IMAGE_BACK, BACK_X, BACK_BOTTOM_Y, 9, 0);
    Sprite_SetOrderSub(task->backButton, 3);
    if (task->backButton >= 0) {
        Sprite_SetPosSub(task->backButton, BACK_X, BACK_BOTTOM_Y);
    }
    memberCount = Farm_CountMembers(task->farm);
    for (i = 0; i < memberCount; i++) {
        task->stressGauges[i] = StressGauge_Create(FarmMap_GetMemberCharacter(i), FarmMap_GetMemberId(i));
    }
    task->resultGraphic = WindowGraphic_LoadSub(GRAPHIC_RESULT, -1, 9);
    resultDesc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    resultDesc.x = 9;
    resultDesc.y = 7;
    resultDesc.graphic = task->resultGraphic;
    resultDesc.graphicX = 0;
    resultDesc.graphicY = 14;
    resultDesc.width = 20;
    resultDesc.height = 8;
    resultDesc.textFill = 0;
    resultDesc.frameFill = 0;
    resultDesc.textTiles = NO_TILES;
    resultDesc.frameTiles = 108;
    resultDesc.objTiles = NO_TILES;
    resultDesc.callback = 0;
    task->resultWindow = Window_Open(&resultDesc);
    task->goOnSprite = Window_AddSprite(IMAGE_GO_ON, OFF_SCREEN, OFF_SCREEN, 8, 0, 0, 0, -1, task->resultWindow, -1);
    Sprite_SetFlagsSub(Window_GetSprite(task->resultWindow, task->goOnSprite), SPRITE_HIDDEN);
    Window_DrawFrameTextColored(task->resultWindow, 1, 1, 18, 3, Text_GetSystemText(0), 0, 9, 3, FONT_00, DRAW_NORMAL);
    Window_MoveTo(task->resultWindow, OFF_SCREEN, OFF_SCREEN);
}

/* 0x02293BF4 runs when the task ends. It asks for the layers of the main screen, but clears them on the sub screen */
void PenTraining_End(void)
{
    PenTrainingTask *task;
    s32 i;
    s32 memberCount;
    u8 layers[2];                       /* [1] text, [0] frames */

    task = Task_GetCurrent();
    memberCount = Farm_CountMembers(task->farm);
    for (i = 0; i < memberCount; i++) {
        StressGauge_Delete(task->stressGauges[i]);
        task->stressGauges[i] = 0;
    }
    if (task->backButton >= 0) {
        Sprite_DeleteSub(task->backButton);
        task->backButton = -1;
    }
    if (task->titleWindow != NO_WINDOW) {
        Window_Close(task->titleWindow);
        task->titleWindow = NO_WINDOW;
    }
    if (task->titleGraphic >= 0) {
        Graphic_Release(task->titleGraphic);
        task->titleGraphic = -1;
    }
    if (task->goOnSprite >= 0) {
        Window_DeleteSprite(task->resultWindow, task->goOnSprite);
        task->goOnSprite = -1;
    }
    if (task->resultWindow != NO_WINDOW) {
        Window_Close(task->resultWindow);
        task->resultWindow = NO_WINDOW;
    }
    if (task->resultGraphic >= 0) {
        Graphic_Release(task->resultGraphic);
        task->resultGraphic = -1;
    }
    Window_GetLayersMain(&layers[1], &layers[0]);
    Background_FillSub(layers[1], 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(layers[0], 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    FarmMap_HideCursor();
    sPenTrainingTaskId = 0;
}

/* 0x02293D34 choose a member (not one with MAX_STRESS), draw and apply the result, show mark, sprite, number and window, and again */
void PenTraining_Task(void)
{
    PenTrainingTask *task;
    WindowPlace *window;
    s32 cancelled;
    s16 spriteX;
    s16 spriteY;
    s32 touchX;

    task = PenTraining_GetTask();
    cancelled = 0;
    window = Window_Get(task->resultWindow);
    spriteX = (window->x + 10) * 8;
    window = Window_Get(task->resultWindow);
    spriteY = (window->y + 7) * 8;
    Window_SetSpritePosition(task->resultWindow, task->goOnSprite, spriteX, spriteY);

    switch (task->state) {
    case PEN_CHOOSE:
        {
            s16 cursor[2] = { 0, 0 };

            FarmMap_GetCursorScreenPos(cursor);
            if (cursor[1] < 48 && task->titleAtBottom != 1) {
                Window_MoveTo(task->titleWindow, 0, TITLE_BOTTOM_Y);
                if (task->backButton >= 0) {
                    Sprite_SetPosSub(task->backButton, BACK_X, BACK_TOP_Y);
                }
                task->titleAtBottom = 1;
            } else if (cursor[1] > 144 && task->titleAtBottom != 0) {
                Window_MoveTo(task->titleWindow, 0, TITLE_TOP_Y);
                if (task->backButton >= 0) {
                    Sprite_SetPosSub(task->backButton, BACK_X, BACK_BOTTOM_Y);
                }
                task->titleAtBottom = 0;
            }
        }
        if (Touch_IsPressed() != 0) {
            touchX = Touch_GetX();
            if (Sprite_ContainsSub(task->backButton, touchX, Touch_GetY())) {
                cancelled = 1;
            }
        } else if (Keys_Pressed() & KEY_B) {
            cancelled = 1;
        }
        if (cancelled) {
            Sound_PlayEffect(SOUND_CANCEL);
            Task_EndById(sPenTrainingTaskId);
            return;
        }
        if (!(Keys_Pressed() & KEY_A) && Touch_IsTapped() == 0) {
            return;
        }
        task->member = FarmMap_GetSelected();
        if (task->member < 0) {
            return;
        }
        if (((DigimonData *)StressGauge_GetDigimon(task->stressGauges[task->member]))->stress == MAX_STRESS) {
            Sound_PlayEffect(SOUND_ERROR);
            return;
        }
        task->result = Training_DrawResult(task->training);
        task->state = PEN_APPLY;
        return;

    case PEN_APPLY:
        FarmMap_GetCursorPos(0, &task->cursorX, &task->cursorY);
        FarmMap_HideCursor();
        Window_MoveTo(task->titleWindow, 0, OFF_SCREEN);
        Sprite_SetPosSub(task->backButton, OFF_SCREEN, OFF_SCREEN);
        PenTraining_SetUpShow(&task->show, task->result, task->training, task->member);
        PenTraining_ApplyResult(task);
        Window_MoveTo(task->resultWindow, sPenResultPlaces[task->show.place][0], sPenResultPlaces[task->show.place][1]);
        if (!(task->show.parts & SHOW_MARK)) {
            task->state = PEN_SHOW;
            return;
        }
        task->show.markScript = PenTraining_ShowMark(task->show.markX, task->show.markY, task->show.mark, 40);
        task->state = PEN_MARK;
        return;

    case PEN_MARK:
        if (task->show.soundWait != 0) {
            if (task->show.soundWait == 1) {
                Sound_PlayEffect(SOUND_GREAT_SUCCESS);
            }
            task->show.soundWait--;
        }
        if (Script_IsRunning(task->show.markScript) == 1) {
            return;
        }
        task->state = PEN_SHOW;
        /* fall through */

    case PEN_SHOW:
        if (task->show.parts & SHOW_SPRITE) {
            task->show.sprite = Sprite_CreateSub(task->show.image, task->show.x, task->show.y, 3, 0);
            Sprite_SetAnimSub(task->show.sprite, 0, 1);
            Sound_PlayEffect(task->show.successShow->sound);
        }
        if (task->show.parts & SHOW_NUMBER) {
            task->show.numberScript = PenTraining_ShowNumber(task->show.change, task->show.numberX, task->show.numberY);
        }
        Window_SlideTo(task->resultWindow, sPenResultPlaces[task->show.place][2], sPenResultPlaces[task->show.place][3], 2, 2);
        Sprite_SetFlagsSub(Window_GetSprite(task->resultWindow, task->goOnSprite), SPRITE_HIDDEN);
        task->state = PEN_SHOWING;
        return;

    case PEN_SHOWING:
        if ((task->show.parts & SHOW_SPRITE) && task->show.sprite >= 0) {
            if (Sprite_IsAnimDoneSub(task->show.sprite) == 0) {
                return;
            }
            Sprite_DeleteSub(task->show.sprite);
            task->show.sprite = -1;
        }
        if ((task->show.parts & SHOW_NUMBER) && Script_IsRunning(task->show.numberScript) == 1) {
            return;
        }
        task->state = PEN_SHOWN;
        return;

    case PEN_SHOWN:
        Sprite_ClearFlagsSub(Window_GetSprite(task->resultWindow, task->goOnSprite), SPRITE_HIDDEN);
        task->state = PEN_WAIT;
        return;

    case PEN_WAIT:
        if (Window_IsMoving(task->resultWindow) == 1) {
            return;
        }
        if (!(Keys_Pressed() & (KEY_A | KEY_B)) && Touch_IsPressed() == 0) {
            return;
        }
        Sound_PlayEffect(SOUND_CONFIRM);
        Window_SlideTo(task->resultWindow, sPenResultPlaces[task->show.place][0], sPenResultPlaces[task->show.place][1], 2, 2);
        task->state = PEN_CLOSE_WINDOW;
        return;

    case PEN_CLOSE_WINDOW:
        if (Window_IsMoving(task->resultWindow) != 1) {
            task->state = PEN_AGAIN;
        }
        return;

    case PEN_AGAIN:
        FarmMap_ShowCursor(Training_GetPicture(task->training), task->cursorX, task->cursorY);
        if (task->titleAtBottom == 0) {
            Window_MoveTo(task->titleWindow, 0, TITLE_TOP_Y);
            Sprite_SetPosSub(task->backButton, BACK_X, BACK_BOTTOM_Y);
        } else {
            Window_MoveTo(task->titleWindow, 0, TITLE_BOTTOM_Y);
            Sprite_SetPosSub(task->backButton, BACK_X, BACK_TOP_Y);
        }
        task->state = PEN_CHOOSE;
        return;
    }
}

/* 0x02294284 shows the mark of a result (MARK_...) for some frames. Answer: thread of the script */
s32 PenTraining_ShowMark(s32 x, s32 y, s32 mark, s32 frames)
{
    s32 script = Script_Start(SCRIPT_MARK);

    Script_SetReg(script, 0, x);
    Script_SetReg(script, 1, y);
    Script_SetReg(script, 2, mark);
    Script_SetReg(script, 3, 0);
    Script_SetReg(script, 4, frames);
    Script_SetReg(script, 5, IMAGE_RESULT_MARK);
    return script;
}

/* 0x02294318 lets the digits of a number and its sign jump, one after the other from the right; x is the middle. Numbers above 9999
 * become 9999. Answer: thread of the sign, which is over last */
s32 PenTraining_ShowNumber(s32 number, s32 x, s32 y)
{
    s32 letters;
    s32 width;
    u8 script;
    s32 i;
    s32 left;                           /* pixels from the last digit */
    s32 delay;
    s16 rest;

    if (number < 0) {
        rest = -number;
    } else {
        rest = number;
    }
    if (number > 9999) {
        rest = 9999;
    }
    if (rest > 999) {
        letters = 4;
    } else if (rest > 99) {
        letters = 3;
    } else if (rest > 9) {
        letters = 2;
    } else {
        letters = 1;
    }
    letters++;                          /* the sign */
    width = letters * DIGIT_WIDTH;
    i = 0;
    left = 0;
    delay = 0;
    for (;;) {
        script = Script_Start(SCRIPT_DIGIT);
        Script_SetReg(script, 0, x - left + width / 2);
        Script_SetReg(script, 1, y);
        Script_SetReg(script, 2, rest % 10);
        Script_SetReg(script, 3, delay);
        Script_SetReg(script, 4, 60 - delay);
        Script_SetReg(script, 5, IMAGE_DIGITS);
        rest /= 10;
        if (rest == 0) {
            break;
        }
        left += DIGIT_WIDTH;
        delay += 10;
        i++;
    }
    script = Script_Start(SCRIPT_DIGIT);
    Script_SetReg(script, 0, x - (i + 1) * DIGIT_WIDTH + width / 2);
    Script_SetReg(script, 1, y);
    if (number < 0) {
        Script_SetReg(script, 2, DIGIT_MINUS);
    } else {
        Script_SetReg(script, 2, DIGIT_PLUS);
    }
    Script_SetReg(script, 3, (i + 1) * 10);
    Script_SetReg(script, 4, 60 - (i + 1) * 10);
    Script_SetReg(script, 5, IMAGE_DIGITS);
    Script_Wake(script);
    return script;
}

/* 0x0229453C fills PenShow for a result: failed badly = mark and number, failed = mark, success = sprite and number, great success = all.
 * training: row of the table of trainings; member: its place on the farm */
void PenTraining_SetUpShow(PenShow *show, s32 result, s32 training, s32 member)
{
    Rect16 box;                         /* of the Digimon on the screen */
    CharacterView *character;
    s16 spriteX;
    s16 spriteY;
    s16 numberX;
    s16 numberY;

    box = Character_GetBoxSub(FarmMap_GetMemberCharacter(member));
    character = Character_GetSub(FarmMap_GetMemberCharacter(member));
    if (box.y < 96) {
        show->place = 1;
    } else {
        show->place = 0;
    }
    show->successShow = Training_GetSuccessShow(training);
    show->effect = Training_GetEffect(training);
    switch (show->successShow->place) {
    case PLACE_FEET:
        spriteX = box.x + box.w / 2;
        spriteY = box.y + box.h;
        break;
    case PLACE_MIDDLE:
        spriteX = box.x + box.w / 2;
        spriteY = box.y + box.h / 2;
        break;
    case PLACE_TOP:
        spriteX = box.x + box.w / 2;
        spriteY = box.y + box.h - character->shape->height;
        break;
    }
    numberX = box.x + box.w / 2;
    numberY = box.y + box.h - 32;
    switch (result) {
    case TRAINING_FAILED_BADLY:
        show->parts = SHOW_MARK | SHOW_NUMBER;
        show->mark = MARK_FAILED_BADLY;
        show->markX = numberX;
        show->markY = numberY;
        show->markScript = 0;
        show->soundWait = 0;
        show->change = show->effect->failedBadly;
        show->numberX = numberX;
        show->numberY = numberY;
        show->numberScript = 0;
        show->max = show->effect->max;
        return;
    case TRAINING_FAILED:
        show->parts = SHOW_MARK;
        show->mark = MARK_FAILED;
        show->markX = numberX;
        show->markY = numberY;
        show->markScript = 0;
        show->soundWait = 0;
        return;
    case TRAINING_SUCCESS:
        show->parts = SHOW_SPRITE | SHOW_NUMBER;
        show->image = show->successShow->sprite;
        show->x = spriteX;
        show->y = spriteY;
        show->sprite = -1;
        show->change = show->effect->success;
        show->numberX = numberX;
        show->numberY = numberY;
        show->numberScript = 0;
        show->max = show->effect->max;
        return;
    case TRAINING_GREAT_SUCCESS:
        show->parts = SHOW_SPRITE | SHOW_MARK | SHOW_NUMBER;
        show->mark = MARK_GREAT_SUCCESS;
        show->markX = numberX;
        show->markY = numberY;
        show->markScript = 0;
        show->soundWait = 3;
        show->image = show->successShow->sprite;
        show->x = spriteX;
        show->y = spriteY;
        show->sprite = -1;
        show->change = show->effect->greatSuccess;
        show->numberX = numberX;
        show->numberY = numberY;
        show->numberScript = 0;
        show->max = show->effect->max;
        return;
    }
}

/* 0x022947E8 writes a number with leading spaces and, if it is negative, LETTER_MINUS in front of it. Answer: the place behind it */
u16 *PenTraining_WriteNumber(s32 number, s32 digits, u16 *buf)
{
    s32 i;
    s32 amount = number;
    u16 *end;

    if (number < 0) {
        amount = -number;
    }
    end = Text_FromNumber(amount, digits, buf, 0);
    for (i = 0; buf[i] == LETTER_SPACE; i++) {
    }
    if (number < 0) {
        buf[i - 1] = LETTER_MINUS;
    }
    return end;
}

/* 0x02294844 gives the Digimon what the training brings and one more stress, and writes the window: the result, what rises or falls,
 * and the value before and after or the experience. A training that failed changes nothing but the stress */
void PenTraining_ApplyResult(PenTrainingTask *task)
{
    Box8 box;
    s32 before;
    s32 after;
    u16 tile;
    s16 change;
    s32 falls;
    s32 textId;
    u16 *buf;
    u16 *end;
    FarmEffect *effect;
    s32 exp;
    void *digimon;

    box = sPenTrainingLayout.box;
    tile = 0;
    switch (task->result) {
    case TRAINING_FAILED_BADLY:
    default:
        effect = task->show.effect;
        change = effect->failedBadly;
        break;
    case TRAINING_FAILED:
        effect = task->show.effect;
        change = effect->failed;
        break;
    case TRAINING_SUCCESS:
        effect = task->show.effect;
        change = effect->success;
        break;
    case TRAINING_GREAT_SUCCESS:
        effect = task->show.effect;
        change = effect->greatSuccess;
        break;
    }
    if (change < 0) {
        falls = 1;
    } else {
        falls = 0;
    }
    textId = sPenResultTexts[Effect_GetGroup(effect->kind)][falls];
    Window_DrawFrameGraphic(task->resultWindow, task->resultGraphic, sPenTrainingLayout.rect, 0, 0);

    box.x = 1;
    box.y = 1;
    box.w = 18;
    box.h = 2;
    if (task->result == TRAINING_FAILED) {
        box.y += 2;
    }
    Window_DrawFrameTextColored(task->resultWindow, box.x, box.y, box.w, box.h, Text_GetSystemText(task->result + TEXT_RESULTS), 0,
                                9, 3, FONT_00, DRAW_CENTERED);
    tile += box.w * box.h;

    if (task->result == TRAINING_FAILED) {
        TrainingScreen_AddStress(StressGauge_GetDigimon(task->stressGauges[task->member]));
        return;
    }

    TextInsert_SetText(0, Text_GetSystemText((task->show.effect->kind & 0xff) + TEXT_EFFECT_WORDS));
    box.x = 1;
    box.y = 3;
    box.h = 2;
    box.w = 18;
    Window_DrawFrameTextColored(task->resultWindow, box.x, box.y, box.w, box.h, Text_GetSystemText(textId), tile, 9, 3, FONT_00,
                                DRAW_CENTERED);
    tile += box.w * box.h;

    buf = Video_AllocForFrame(32);
    before = 1357;                      /* these two only fill the variables */
    after = 2468;
    exp = 0;
    digimon = StressGauge_GetDigimon(task->stressGauges[task->member]);
    box.x = 1;
    box.y = 5;
    box.w = 18;
    box.h = 2;

    switch (task->show.effect->kind) {
    default:
        before = 0;
        after = 0;
        break;
    case EFFECT_MAX_HP:
        Digimon_ChangeMaxHp(digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_MAX_MP:
        Digimon_ChangeMaxMp(digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_ATTACK:
        Digimon_ChangeValue(VALUE_ATTACK, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_DEFENSE:
        Digimon_ChangeValue(VALUE_DEFENSE, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_SPIRIT:
        Digimon_ChangeValue(VALUE_SPIRIT, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_APTITUDE:
        Digimon_ChangeValue(VALUE_APTITUDE, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_SPEED:
        Digimon_ChangeValue(VALUE_SPEED, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_FRIENDSHIP:
        Digimon_ChangeValue(VALUE_FRIENDSHIP, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_RESIST_FIRE:
        Digimon_ChangeResist(ELEMENT_FIRE, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_RESIST_WIND:
        Digimon_ChangeResist(ELEMENT_WIND, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_RESIST_THUNDER:
        Digimon_ChangeResist(ELEMENT_THUNDER, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_RESIST_WATER:
        Digimon_ChangeResist(ELEMENT_WATER, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_RESIST_STEEL:
        Digimon_ChangeResist(ELEMENT_STEEL, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_RESIST_HOLY:
        Digimon_ChangeResist(ELEMENT_HOLY, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_RESIST_DARK:
        Digimon_ChangeResist(ELEMENT_DARK, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_RESIST_EARTH:
        Digimon_ChangeResist(ELEMENT_EARTH, digimon, task->show.change, task->show.max, &before, &after);
        break;
    case EFFECT_RESIST_ALL:             /* nothing is done here for this one */
        before = 0;
        after = 0;
        break;
    case EFFECT_EXP_DRAGON:
        exp = task->show.change;
        if (exp > 0) {
            Digimon_AddFarmExp(FAMILY_DRAGON, digimon, exp);
        }
        break;
    case EFFECT_EXP_BEAST:
        exp = task->show.change;
        if (exp > 0) {
            Digimon_AddFarmExp(FAMILY_BEAST, digimon, exp);
        }
        break;
    case EFFECT_EXP_AQUAN:
        exp = task->show.change;
        if (exp > 0) {
            Digimon_AddFarmExp(FAMILY_AQUAN, digimon, exp);
        }
        break;
    case EFFECT_EXP_BIRD:
        exp = task->show.change;
        if (exp > 0) {
            Digimon_AddFarmExp(FAMILY_BIRD, digimon, exp);
        }
        break;
    case EFFECT_EXP_INSECT_PLANT:
        exp = task->show.change;
        if (exp > 0) {
            Digimon_AddFarmExp(FAMILY_INSECT_PLANT, digimon, exp);
        }
        break;
    case EFFECT_EXP_MACHINE:
        exp = task->show.change;
        if (exp > 0) {
            Digimon_AddFarmExp(FAMILY_MACHINE, digimon, exp);
        }
        break;
    case EFFECT_EXP_DARK:
        exp = task->show.change;
        if (exp > 0) {
            Digimon_AddFarmExp(FAMILY_DARK, digimon, exp);
        }
        break;
    case EFFECT_EXP_HOLY:
        exp = task->show.change;
        if (exp > 0) {
            Digimon_AddFarmExp(FAMILY_HOLY, digimon, exp);
        }
        break;
    }

    if (exp == 0) {
        end = PenTraining_WriteNumber(before, 8, buf);
        *end = LETTER_ARROW_RIGHT;
        end = PenTraining_WriteNumber(after, 8, end + 1);
        *end = LETTER_END;
        box.h = 2;
        Window_DrawFrameTextColored(task->resultWindow, box.x, box.y, box.w, box.h, buf, tile, 9, 3, FONT_00,
                                    DRAW_FIXED_WIDTH | DRAW_CENTERED);
    } else {
        TextInsert_SetNumberShort(0, exp);
        box.h = 2;
        Window_DrawFrameTextColored(task->resultWindow, box.x, box.y, box.w, box.h, Text_GetSystemText(TEXT_OBTAINED), tile, 9,
                                    3, FONT_00, DRAW_CENTERED);
    }
    TrainingScreen_AddStress(digimon);
}
