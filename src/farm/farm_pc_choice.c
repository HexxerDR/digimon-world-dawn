/* ov06 0x0228FA88-0x02290034, 10 functions. Tables at 0x02297E64, 0x022987A0 and 0x022987E0, variable at 0x02298B40.
 * FarmPcChoice_: the two buttons on the first screen of the farm computer: "Change Farm Island settings." and "Change out Digimon.", as
 * the help line says. FarmPcMenu_ (farm_pc_menu.c) opens it and acts on the answer. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* sprites, places of sFarmPcChoiceSprites */
enum {
    CHOICE_BUTTON_BACK = 0,
    CHOICE_BUTTON_OK = 1,
    CHOICE_ROW_FARMS = 2,
    CHOICE_ROW_DIGIMON = 3,
    CHOICE_SPRITES = 4
};

enum {
    ROWS = 2,

    IMAGE_ROW = 0x256,
    GRAPHIC_HELP = 100,

    WAIT_ONE_FRAME = 999,               /* FarmPcChoiceTask.wait */
    TASK_PRIORITY = 0x110
};

/* ---- types ---- */

/* The task */
typedef struct {
    void *run;
    u8 pad4[0xc];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 active;                         /* 0x1c: 0 = stands still */
    s32 wait;                           /* 0x20: not 0 = does nothing; WAIT_ONE_FRAME after every answer */
    s32 cursor;                         /* 0x24: row, FARM_PC_FARMS or FARM_PC_DIGIMON */
    s32 choice;                         /* 0x28: the same at the end of the last frame */
    s8 graphic;                         /* 0x2c */
    u8 window;                          /* 0x2d: the help line */
    u8 pad2e[2];
    s32 sprites;                        /* 0x30: sprite group */
    s32 input;                          /* 0x34: FARM_PC_NOTHING... */
} FarmPcChoiceTask;

/* Numbers of system texts */
typedef struct {
    s32 rows[ROWS];
} HelpTexts;

/* ---- functions of this file (the others stand in the shared headers) ---- */

FarmPcChoiceTask *FarmPcChoice_GetTask(void);
void FarmPcChoice_DrawHelp(FarmPcChoiceTask *task);
void FarmPcChoice_Init(FarmPcChoiceTask *task, s32 choice);

/* ---- tables and variable ---- */

/* 0x02297E64 the help line for each row */
const HelpTexts sFarmPcChoiceHelp = { { 208, 209 } };
/* 0x022987A0 */
SpriteEntry sFarmPcChoiceSprites[CHOICE_SPRITES] = {
    { IMAGE_END, 16, 192, 2, 0, 0, 2, 0, ANIM_FOREVER, 0 },
    { IMAGE_CONFIRM, 56, 192, 2, 0, 0, 2, 0, ANIM_FOREVER, 0 },
    { IMAGE_ROW, 128, 72, 0, 0, 0, 2, 0, ANIM_FOREVER, 0 },
    { IMAGE_ROW, 128, 102, 0, 0, 0, 2, 2, ANIM_FOREVER, 0 }
};
/* 0x022987E0 the labels 0 and 1 light up this row; 3 (hide all) and 4 (show all) are not used */
s16 sFarmPcChoiceScript[42] = {
    SPRITE_CMD_LABEL, 0,
    SPRITE_CMD_SET_ANIM, CHOICE_ROW_FARMS, 1, 1, -1, -1,
    SPRITE_CMD_SET_ANIM, CHOICE_ROW_DIGIMON, 2, 1, -1, -1,
    SPRITE_CMD_STOP,
    SPRITE_CMD_LABEL, 1,
    SPRITE_CMD_SET_ANIM, CHOICE_ROW_FARMS, 0, 1, -1, -1,
    SPRITE_CMD_SET_ANIM, CHOICE_ROW_DIGIMON, 3, 1, -1, -1,
    SPRITE_CMD_STOP,
    SPRITE_CMD_LABEL, 3,
    SPRITE_CMD_SHOW, -1, 0,
    SPRITE_CMD_STOP,
    SPRITE_CMD_LABEL, 4,
    SPRITE_CMD_SHOW, -1, 1,
    SPRITE_CMD_STOP
};
/* 0x02298B40 0 = not open */
s32 sFarmPcChoiceTaskId;

/* ---- functions ---- */

/* 0x0228FA88 the task, 0 if there is none */
FarmPcChoiceTask *FarmPcChoice_GetTask(void)
{
    if (sFarmPcChoiceTaskId != 0) {
        return Task_GetById(sFarmPcChoiceTaskId);
    }
    return 0;
}

/* 0x0228FAAC opens the buttons. choice: where the cursor starts */
void FarmPcChoice_Open(s32 choice)
{
    FarmPcChoiceTask *task = Task_Create(FarmPcChoice_Task, TASK_PRIORITY);

    task->onEnd = FarmPcChoice_End;
    task->run = FarmPcChoice_Task;
    FarmPcChoice_Init(task, choice);
    sFarmPcChoiceTaskId = Task_GetId(task);
}

/* 0x0228FAFC closes them */
void FarmPcChoice_Close(void)
{
    if (sFarmPcChoiceTaskId != 0) {
        Task_EndById(sFarmPcChoiceTaskId);
    }
}

/* 0x0228FB1C what the player has done in this frame: FARM_PC_NOTHING, FARM_PC_CHOSEN, FARM_PC_CANCELLED */
s32 FarmPcChoice_GetInput(void)
{
    return FarmPcChoice_GetTask()->input;
}

/* 0x0228FB2C FARM_PC_CHOICE_PAUSED: back and OK go away, no input; FARM_PC_CHOICE_ACTIVE: on again */
void FarmPcChoice_SetActive(s32 mode)
{
    FarmPcChoiceTask *task = FarmPcChoice_GetTask();

    switch (mode) {
    case FARM_PC_CHOICE_PAUSED:
        SpriteGroup_Hide(task->sprites, CHOICE_BUTTON_BACK);
        SpriteGroup_Hide(task->sprites, CHOICE_BUTTON_OK);
        task->active = 0;
        break;
    case FARM_PC_CHOICE_ACTIVE:
        SpriteGroup_Show(task->sprites, CHOICE_BUTTON_BACK);
        SpriteGroup_Show(task->sprites, CHOICE_BUTTON_OK);
        task->active = 1;
        break;
    }
}

/* 0x0228FB98 the chosen row: FARM_PC_FARMS or FARM_PC_DIGIMON */
s32 FarmPcChoice_GetChoice(void)
{
    return FarmPcChoice_GetTask()->choice;
}

/* 0x0228FBA8 writes what the chosen row does */
void FarmPcChoice_DrawHelp(FarmPcChoiceTask *task)
{
    HelpTexts texts = sFarmPcChoiceHelp;
    u16 *text = Text_Get(gSystemTexts, texts.rows[task->cursor]);

    Window_DrawFrameTextColored(task->window, 2, 2, 28, 2, text, 0, 1, 3, FONT_00, DRAW_CENTERED);
}

/* 0x0228FC2C opens help line and sprites and puts the cursor to the first choice */
void FarmPcChoice_Init(FarmPcChoiceTask *task, s32 choice)
{
    WindowDesc desc;

    task->wait = 0;
    task->active = 1;
    task->choice = choice;
    task->cursor = choice;
    if (choice >= FARM_PC_DIGIMON) {
        task->cursor = FARM_PC_DIGIMON;
    } else if (choice <= FARM_PC_FARMS) {
        task->cursor = FARM_PC_FARMS;
    }
    task->graphic = -1;
    task->window = NO_WINDOW;
    task->graphic = WindowGraphic_LoadSub(GRAPHIC_HELP, NEW_TILES, 1);
    desc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    desc.x = 0;
    desc.y = 1;
    desc.graphic = task->graphic;
    desc.graphicX = 0;
    desc.graphicY = 0;
    desc.width = 32;
    desc.height = 6;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = 28 * 2;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->window = Window_Open(&desc);
    task->sprites = -1;
    task->sprites = SpriteGroup_Create(sFarmPcChoiceSprites, CHOICE_SPRITES, 0, GROUP_SCREEN_SUB);
    SpriteGroup_SetScript(task->sprites, sFarmPcChoiceScript);
    SpriteGroup_RunLabel(task->sprites, task->cursor);
    FarmPcChoice_DrawHelp(task);
}

/* 0x0228FD34 runs when the task ends */
void FarmPcChoice_End(void)
{
    u8 textLayer;
    u8 frameLayer;
    FarmPcChoiceTask *task = Task_GetCurrent();

    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
        task->sprites = -1;
    }
    if (task->window != NO_WINDOW) {
        Window_Close(task->window);
        task->window = NO_WINDOW;
    }
    if (task->graphic >= 0) {
        WindowGraphic_Release(task->graphic);
        task->graphic = -1;
    }
    Window_GetLayersSub(&textLayer, &frameLayer);
    Background_FillSub(textLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(frameLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    sFarmPcChoiceTaskId = 0;
}

/* 0x0228FDE8 pen and keys; a tap on the chosen row confirms it */
void FarmPcChoice_Task(void)
{
    FarmPcChoiceTask *task = FarmPcChoice_GetTask();

    task->input = FARM_PC_NOTHING;
    if (task->active == 0) {
        return;
    }
    if (task->wait != 0) {
        if (task->wait == WAIT_ONE_FRAME) {
            task->wait = 0;
        }
        return;
    }
    if (Touch_IsHeld() != 0) {
        s32 cursor = task->cursor;
        s32 x = Touch_GetX();
        s32 touched = SpriteGroup_FindAt(task->sprites, -1, x, Touch_GetY());
        s32 pressed = Touch_IsPressed();

        switch (touched) {
        case CHOICE_BUTTON_BACK:
            if (pressed != 0) {
                Sound_PlayEffect(SOUND_CANCEL);
                task->input = FARM_PC_CANCELLED;
                task->wait = WAIT_ONE_FRAME;
            }
            break;
        case CHOICE_BUTTON_OK:
            if (pressed != 0) {
                Sound_PlayEffect(SOUND_CONFIRM);
                task->input = FARM_PC_CHOSEN;
                task->wait = WAIT_ONE_FRAME;
            }
            break;
        case CHOICE_ROW_FARMS:
            if (pressed != 0 && task->cursor == FARM_PC_FARMS) {
                Sound_PlayEffect(SOUND_CONFIRM);
                task->input = FARM_PC_CHOSEN;
                task->wait = WAIT_ONE_FRAME;
            } else {
                cursor = FARM_PC_FARMS;
            }
            break;
        case CHOICE_ROW_DIGIMON:
            if (pressed != 0 && task->cursor == FARM_PC_DIGIMON) {
                Sound_PlayEffect(SOUND_CONFIRM);
                task->input = FARM_PC_CHOSEN;
                task->wait = WAIT_ONE_FRAME;
            } else {
                cursor = FARM_PC_DIGIMON;
            }
            break;
        }
        if (cursor != task->cursor) {
            Sound_PlayEffect(SOUND_CURSOR);
            task->cursor = cursor;
            SpriteGroup_RunLabel(task->sprites, cursor);
            FarmPcChoice_DrawHelp(task);
        }
    } else {
        s32 step = 0;

        if (Keys_RepeatedUntilEnd(KEY_UP, task->cursor == 0) != 0) {
            step = -1;
        }
        if (Keys_RepeatedUntilEnd(KEY_DOWN, task->cursor == ROWS - 1) != 0) {
            step = 1;
        }
        if (step != 0) {
            Sound_PlayEffect(SOUND_CURSOR);
            task->cursor = (task->cursor + ROWS + step) % ROWS;
            SpriteGroup_RunLabel(task->sprites, task->cursor);
            FarmPcChoice_DrawHelp(task);
        }
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->input = FARM_PC_CANCELLED;
            task->wait = WAIT_ONE_FRAME;
        } else if (Keys_Pressed() & KEY_A) {
            task->input = FARM_PC_CHOSEN;
            Sound_PlayEffect(SOUND_CONFIRM);
            task->wait = WAIT_ONE_FRAME;
        }
    }
    task->choice = task->cursor;
}
