/* What runs the game: tasks, keys and pen, cursor and dialogs, overlays, scenes. */
#ifndef SHARED_ENGINE_H
#define SHARED_ENGINE_H
#include "types.h"
#include "shared/common.h"

/* ---- constants ---- */

/* Task.id that means "no task" in variables that keep one. 0 and 1 belong to the ends of the task list. */
enum {
    NO_TASK = -1
};

/* Numbers for Overlay_Load. They are not the overlay numbers, gOverlayNumbers translates them. Overlays of one group share their
 * memory, so only one of them is loaded at a time. */
enum {
    OVERLAY_BATTLE = 0,         /* ov02 */
    OVERLAY_MAP = 1,            /* ov00 */
    OVERLAY_OV01 = 2,           /* shares its memory with the maps */
    OVERLAY_OV06 = 3,
    OVERLAY_OV07 = 4,
    OVERLAY_WIRELESS = 5,       /* ov03, the wireless library */
    OVERLAY_OV08 = 6,
    OVERLAY_SHOP = 7,           /* ov09 */
    OVERLAY_OV10 = 8,
    OVERLAY_OV11 = 9,
    OVERLAY_OV12 = 10,
    OVERLAY_OV13 = 11,
    OVERLAY_OV14 = 12,
    OVERLAY_OV17 = 13,
    OVERLAY_OV16 = 14,
    OVERLAY_OV15 = 15,
    OVERLAY_OV04 = 16,          /* nobody asks for it by this number, but by the next */
    OVERLAY_NONE = 18,
    OVERLAY_OV04_ALIAS = 19     /* Overlay_Load makes 16 of it */
};

/* Dialog_GetAnswer, ChoiceBox_GetAnswer and the menus made like them. ChoiceBox also gives the number of the answer. A notice without a
 * choice gives ANSWER_YES once it is confirmed. */
enum {
    ANSWER_WAITING = -1,            /* still open */
    ANSWER_YES = 0,
    ANSWER_NO = 1,
    ANSWER_CANCELLED = 9999         /* ChoiceBox: B; Dialog: there is no box */
};

/* First parameter of Cursor_Create */
enum {
    CURSOR_NO_WRAP = 1,         /* stops at every edge */
    CURSOR_SAME_ROW = 2,        /* left and right only to places of the same height */
    CURSOR_SAME_COLUMN = 4,     /* up and down only to places of the same column */
    CURSOR_SILENT = 8,
    CURSOR_NO_WRAP_X = 0x10,    /* stops at the left and right edge */
    CURSOR_NO_WRAP_Y = 0x20,    /* stops at the upper and lower edge */
    CURSOR_USE_MIDDLES = 0x40,  /* compares the middles of the places, not their corners */
    CURSOR_PAUSED = 0x80        /* Cursor_Pause, Cursor_Resume */
};

/* Flags of a place of the cursor, for Cursor_AddRect, Cursor_AddSprite and Cursor_AddCharacter, which add the kind themselves */
enum {
    SPOT_RECT = 1,
    SPOT_SPRITE = 2,
    SPOT_PEN_ONLY = 8,          /* the pen can touch it, the keys skip it; it does not become the choice */
    SPOT_CHARACTER = 0x10,
    SPOT_DISABLED = 0x20,       /* Cursor_DisableSpot, Cursor_EnableSpot */
    SPOT_AT_FEET = 0x40         /* place of the character itself and not of the rectangle around it */
};

/* Flags of Dialog_Open and Dialog_SetText */
enum {
    DIALOG_NO_QUESTION = 2,     /* only a text; A, B or the pen goes on */
    DIALOG_MAIN = 4,            /* main screen, else sub screen */
    DIALOG_PALETTE_LOADED = 8,  /* the colours are there already: a negative number makes the graphic take over only the number */
    DIALOG_STAY = 0x40,         /* with DIALOG_NO_QUESTION: waits for nobody, the caller closes it */
    DIALOG_ONE_ANSWER = 0x100,
    DIALOG_UPPER = 0x200,       /* two rows higher */
    DIALOG_PASSING_NOTE = 0x400,      /* comes from the left, stays for 120 frames and closes itself */
    DIALOG_FULL_WIDTH = 0x800,
    DIALOG_WIDE_TEXT = 0x4000
};

/* Flags of ChoiceBox_Open */
enum {
    CHOICE_NO_CANCEL = 1,       /* B does nothing */
    CHOICE_START_SECOND = 2,    /* the cursor starts on the second answer */
    CHOICE_SUB = 4,             /* sub screen, else main screen */
    CHOICE_NO_ANSWERS = 8,      /* set by the function if an answer is missing: only a text */
    CHOICE_NO_QUESTION = 0x10,  /* set by the function if the question is missing */
    CHOICE_SILENT = 0x20,
    CHOICE_QUESTION_LEFT = 0x40,    /* question not centered */
    CHOICE_ANSWERS_LEFT = 0x80,     /* answers not centered */
    CHOICE_NO_BLEND = 0x100,    /* set by the task if the map blends its own layers */
    CHOICE_OTHER_SOUND = 0x200
};

/* Scene_Start: which screen runs while the map is closed */
enum {
    SCENE_DIGILAB = 0,              /* overlay 8: the DigiLab PC: DNA Digivolution of two Digimon, or one changes with a DigiEgg */
    SCENE_NEW_MOVES = 1,            /* overlay 13: a Digimon has no room for its new moves */
    SCENE_NEW_EQUIP = 2,            /* overlay 13: no room for a piece of equipment */
    SCENE_NEW_GOODS = 3             /* overlay 13: no room for farm goods */
};

/* gSceneState */
enum {
    SCENE_SCREEN_DONE = 0x40,       /* set by the screen, Scene_Task goes on */
    SCENE_OVER = 0x80               /* set by Scene_Task, Scene_IsOver asks for it */
};

/* Drifters_Start: the Digimon that walk about behind a menu */
enum {
    DRIFTERS_STOP = 1,              /* set by Drifters_Stop */
    DRIFTERS_SUB = 2,               /* sub screen, else main screen */
    DRIFTERS_PRIORITY_0 = 4,        /* against the backgrounds; without one of these it is 2 */
    DRIFTERS_PRIORITY_1 = 8,
    DRIFTERS_PRIORITY_2 = 0x10,
    DRIFTERS_PRIORITY_3 = 0x20
};

/* Input_IsHeld */
enum {
    INPUT_PEN = 1,
    INPUT_DIRECTIONS = 2,
    INPUT_L_R = 4
};

/* Game_GetVersion. This game always gives VERSION_DAWN. With the other number the home is Darkmoon City */
enum {
    VERSION_DAWN = 0,
    VERSION_DUSK = 1
};

/* ---- types ---- */

/* A value moving along a parabola: Curve_Start fills it, Curve_Step goes one step */
typedef struct Curve {
    s16 step;               /* 0x00: -1 = none */
    s16 steps;
    s32 startX;             /* 0x04: in 4096ths, as the next five */
    s32 startY;
    s32 speedX;
    s32 speedY;
    s32 accelX;
    s32 accelY;
    s16 x;                  /* 0x1c: the place now */
    s16 y;
    s16 endX;               /* 0x20 */
    s16 endY;
} Curve;

/* State of the touch screen (touch_screen.c) */
typedef struct TouchState {
    u16 held;               /* 0x00 */
    u16 pressed;
    u16 released;
    u16 fastRepeat;
    u16 longHeld;
    u16 repeat;
    u16 doubleTap;
    u16 tap;
    u16 flick;
    u16 prevHeld;
    u16 x;                  /* 0x14 */
    u16 y;
    s16 offsetX;
    s16 offsetY;
    u16 flickSpeed;         /* 0x1c */
    u16 flickAngle;
    u16 prevX;
    u16 prevY;
    s16 xOffset;            /* 0x24 */
    s16 yOffset;
    s32 holdFrames;
    s32 longHoldFrames;
    s32 repeatFrames;
    s32 doubleTapFrames;
    s32 doubleTapState;
    u16 doubleTapX;         /* 0x3c */
    u16 doubleTapY;
    s32 tapFrames;
    s32 tapState;
    u16 tapX;
    u16 tapY;
    s16 tapOffsetX;
    s16 tapOffsetY;
} TouchState;

typedef struct TouchVars {
    s32 disabled;
    TouchState touch;
} TouchVars;

/* A sprite of a list for MenuSprites_Create */
typedef struct MenuSprite {
    u16 image;
    s16 x;
    s16 y;
    u16 palette;
    u16 paletteRow;
    u16 anim;
    u16 priority;           /* against the backgrounds */
    u16 onSub;              /* 0x0e: 0 = main screen, 1 = sub screen */
} MenuSprite;

/* A rectangle for the pen in pixels, for TouchArea_Check; the borders belong to it */
typedef struct TouchArea {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} TouchArea;

/* ---- variables ---- */

extern const s16 gCosineTable[];        /* 256 steps of the circle, 1.0 = 256 */
extern const s16 gSineTable[];          /* the same */
extern s32 gDigimonInfoTaskIdSub;       /* task of the second window of digimon_info.c, 0 = none */
extern s32 gDigimonInfoTaskIdMain;      /* task of the first one */
extern TouchVars gTouch;
extern u8 gSceneState;                  /* SCENE_SCREEN_DONE, SCENE_OVER */
extern u16 gSceneNewEntries[4];         /* Scene_SetNewEntries writes seven and new_entry_screens.c reads five: an error of the original */

/* ---- functions, by the file that defines them ---- */

/* engine/cursor_dialogs.c */
void Game_InitData(void);
unsigned long long Text_GetSampleNumber(void);
void Overlay_LoadFirst(void);
s32 Overlay_IsMapLoaded(void);
void Overlay_Load(s32 index); /* OVERLAY_... */
/* Creates a cursor task, returns its id. flags: CURSOR_... onStep: a function or 0 */
s32 Cursor_Create(s16 flags, s32 start, void *onStep);
void Cursor_End(s32 id);
Rect16 Character_GetBoxMain(s32 id);
Rect16 Character_GetBoxSub(s32 id);
void Cursor_Pause(s32 id);
void Cursor_Resume(s32 id);
void Cursor_Select(s32 place, s32 id);
s32 Cursor_TakeTap(s32 id);
s32 Cursor_IsTapped(s32 id);
s32 Cursor_GetChoice(void *cursor); /* the task, not its id; -1 = none */
void *Cursor_GetSpot(s32 place, s32 id); /* entry of 0x0c bytes or 0 */
/* flags of these three: SPOT_... */
s32 Cursor_AddRect(s32 x, s32 y, s32 w, s32 h, u16 flags, s32 id);
s32 Cursor_AddSprite(s16 spriteId, u16 flags, s32 id);
s32 Cursor_AddCharacter(s16 characterId, s32 flags, s32 id);
void Cursor_DisableSpot(s32 place, s32 id);
void Cursor_EnableSpot(s32 place, s32 id);
/* One bit of a field of bytes or halfwords */
void Bits_Set(s32 bit, void *bits);
void Bits_Clear(s32 bit, void *bits);
s32 Bits_Test(s32 bit, void *bits);
void Curve_Start(s16 steps, s16 *points, Curve *curve);
s32 Curve_Step(Curve *curve); /* 0 = it was at the end */
s32 Sprite_IsTapped(u16 id);
s32 Sprite_IsTouchRepeated(u16 id);
s32 Sprite_ContainsMain(u16 id, s16 x, s16 y);
s32 Sprite_ContainsSub(u16 id, s16 x, s16 y);
void Dialog_OpenSystemQuestion(s32 textId, s32 paletteSlot, s32 spritePriority, u32 flags);
/* flags: DIALOG_... */
void Dialog_OpenSystemText(s32 textId, s32 choice, s32 unused, s32 paletteSlot, s32 spritePriority, u16 flags);
void Dialog_Open(u16 *text, s16 choice, s8 paletteSlot, s8 spritePriority, u16 flags);
void Dialog_Close(void);
s32 Dialog_GetAnswer(void);
u32 Dialog_IsWindowMoving(void);
void Dialog_SetSystemText(s16 textId, s32 choice, s32 flags);
void Dialog_Redraw(u16 *text, u16 *lowerText);
/* flags: CHOICE_... A text that is 0 is left out */
void ChoiceBox_OpenOnSub(u16 flags, u16 *answer0, u16 *answer1);
s32 ChoiceBox_GetResult(void);
s32 ChoiceBox_Open(u16 flags, u16 *question, u16 *answer0, u16 *answer1, s16 paletteSlot, s16 fontPalette, s16 spritePriority);
s32 ChoiceBox_GetAnswer(void);
void Screen_ClearMain(void);
void Screen_ClearSub(void);
void Screen_ClearVideoMain(void);
void Screen_ClearVideoSub(void);
void Screen_FadeInMain(u16 color, s32 interval, s32 step);
void Screen_FadeInSub(u16 color, s32 interval, s32 step);
void Screen_FadeOutMain(u16 color, s32 interval, s32 step);
void Screen_FadeOutSub(u16 color, s32 interval, s32 step);
/* level: percent, 0 to 100 */
void Blend_SetLevelMain(u32 layers, s32 level);
void Blend_SetLevelSub(u32 layers, s32 level);
void Blend_SetAgainstRestSub(s32 layers, s32 level, s16 behindLevel);
void Blend_SetMain(s32 layers, u16 behind, s32 level, s16 behindLevel);
void Blend_SetSub(s32 layers, u16 behind, s32 level, s16 behindLevel);
void Blend_EndMain(void);
void Blend_EndSub(void);
/* They return the number of the sprite, -1 = none */
s32 Sprite_CreateWithAnimMain(u16 image, s32 x, s32 y, u16 palette, u16 paletteRow, s16 order, u16 priority, s16 anim);
s32 Sprite_CreateWithAnimSub(u16 image, s32 x, s32 y, u16 palette, u16 paletteRow, s16 order, u16 priority, s16 anim);
void Window_CloseAndClear(void *window); /* one byte, 0xff = none */
u16 *Dialog_GetSystemText(s16 textId);
void *Farm_Find(s32 id); /* SaveFarm or 0 */
/* events: FARM_TALK_... */
void Digimon_AddFarmEvents(s32 digimonId, u32 events);
void Digimon_ClearFarmEvents(s32 digimonId, u32 events);
s32 Farm_AddMemberEvents(s32 farmId, s32 exceptId, u32 events);
void Farm_ClearMemberEvents(s32 farmId, u32 events);
void Digimon_ClearFarmEventsOfAll(u32 events);
s32 Digimon_FindByFlags(u32 flags); /* DIGIMON_... */

/* engine/keys.c */
void Keys_Init(void);
void Keys_Task(void);
void Keys_Reset(void);
void Keys_SetDisabled(s32 disabled);
/* KEY_... */
u16 Keys_Held(void);
u16 Keys_Pressed(void);
u16 Keys_Released(void);
u16 Keys_FastRepeated(void);
u16 Keys_Repeated(void);
u16 Keys_DoublePressed(void);

/* engine/frame_counter.c */
void FrameCounter_Add(void);
s32 FrameCounter_Get(void);

/* engine/touch_screen.c */
void Touch_Init(void);
void Touch_Task(void);
void Touch_Reset(void);
void Touch_SetDisabled(s32 disabled);
u16 Touch_IsHeld(void);
u16 Touch_IsPressed(void);
u16 Touch_IsReleased(void);
u16 Touch_IsRepeated(void);
u16 Touch_IsTapped(void);
u16 Touch_GetX(void);
u16 Touch_GetY(void);
void DebugText_InitLayer(void);
void DebugText_SetColor(s16 color);
void DebugText_Printf(s32 x, s32 y, const void *fmt, ...);
void DebugText_Start(s32 layer); /* LAYER_... */
void DebugText_StopAndClear(void);
void DebugText_Stop(void);

/* engine/task_list.c */
/* A task is void * here: every user has a struct of its own for the variables of its task */
void Task_InitAll(void);
void Task_RunAll(void);
void *Task_Create(void (*run)(void), u16 priority); /* run is called once in each frame */
void Task_End(void *task);
void Task_EndById(u32 id);
void Task_EndByPriority(u32 priority);
void *Task_GetCurrent(void);
void *Task_GetById(u32 id); /* the work area of the task, or 0 */
u32 Task_GetId(void *task);

/* engine/scene_switch.c */
void Scene_Start(s32 kind); /* SCENE_... */
void Scene_Task(void);
u8 Scene_IsOver(void);
void Drifters_Init(u16 flags); /* DRIFTERS_... */
void Drifters_RequestStop(void);
s32 Drifters_Update(void);
s32 Species_GetFormAtStage(s32 species, s32 wantedStage);
void MoveScreen_Start(void);
/* One list of sprites for a menu; index: place in the list */
void MenuSprites_Create(void *list, u32 count);
void MenuSprites_Update(void);
void MenuSprites_Delete(void);
void MenuSprites_SetAnim(u16 index, u16 anim);
void MenuSprites_Show(u16 index, s32 shown);
void MenuSprites_SetPos(u16 index, s16 x, s16 y);
void Scene_SetNewEntries(u16 *entries, void *digimon); /* digimon: the one that learns the moves, or 0 */
s32 Game_GetVersion(void); /* VERSION_... */
s32 Game_IsDawn(void);
s32 Screen_IsUpper(s32 main);
s32 Value_StepHalfway(s32 value, s32 target);
s32 Value_IsNear(s32 a, s32 b); /* 1 = the two differ by 1 at most */
void Screen_FadeIn(s32 main, u16 color, s32 speed);
void Screen_FadeOut(s32 main, u16 color, s32 speed);
s32 Screen_IsFading(s32 main);
s32 Keys_RepeatedUntilEnd(u32 key, s32 atEnd);
s32 Screen_StartPaletteCycle(s32 main, s32 row, s32 first, s32 last, s32 interval); /* returns a number, -1 = none */
void Screen_StopPaletteCycle(s32 main, s32 cycle);
s32 Input_IsHeld(s32 inputs); /* INPUT_... */
s32 Rows_FindAt(Box8 firstRow, s32 count, s32 x, s32 y);
s16 Family_GetIconAnim(s32 family);
s16 Stage_GetIconAnim(s32 stage, void *digimon);
s32 Digimon_GetStateIconAnim(void *digimon);

/* engine/startup.c */
void Game_InitHardware(void);

#endif
