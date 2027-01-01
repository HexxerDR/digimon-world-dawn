/* arm9 0x020E5F94-0x020E6DA8, 14 functions: Credits_, the staff roll on the main screen. For each page nine characters walk from right to
 * left, the player first and then the own Digimon, and the text comes in with the first one. While the pen touches the screen they stand
 * still; one that is touched moves and shows its name. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/title.h"
#include "shared/windows.h"

/* CreditsTask.state */
enum {
    STATE_START_PAGE = 0,
    STATE_WALK = 10,
    STATE_WAIT_FOR_PLAYER = 15,         /* only on the last page: "Fin" stays until a key or the pen */
    STATE_END_PAGE = 20,
    STATE_NEXT_PAGE = 30,
    STATE_DONE = 40
};

/* CreditsWalker.state */
enum {
    WALKER_WALKS = 0,
    WALKER_STANDS = 1,                  /* the pen touches the screen */
    WALKER_TOUCHED = 2                  /* ... and this one */
};

/* CreditsPage.flags */
enum {
    PAGE_STOPS = 1,                     /* the text stays when it has reached the left edge, else it goes on out of the screen */
    PAGE_WAITS = 2
};

enum {
    WALKER_COUNT = 9,
    CAST_MAX = 41,                      /* the player and MAX_DIGIMON */
    CAST_PLAYER = 0,
    CAST_FIRST_DIGIMON = 1,
    FIRST_CAST_SPECIES = 0x61,          /* 0x61 to 0x88 walk if the player has no Digimon */
    CREDITS_TEXT_FILE = 0x11,
    PAGE_END = 0xffff,
    SOUND_FIN = 0x1b,

    WALKERS_Y = 160,
    NAME_Y = 92,                        /* scrolling of the background: puts the name above the characters */
    PICTURE_HEIGHT = 64,                /* of a character whose file gives none */
    NO_SLOT = -1,                       /* CreditsWalker.slot */
    NO_ACTOR = -1                       /* Credits_ShowName: only wipe the last name */
};

/* Who can walk by, 0xc bytes. The poses are numbers of animations in the file of the character. */
typedef struct {
    s32 character;                      /* number of its graphics */
    u8 walkPose;
    u8 standPose;                       /* while the pen touches the screen */
    u8 touchedPose;
    u8 isDigimon;                       /* 0 = the player; chooses the font of the name */
    u16 *name;
} CreditsActor;

/* One of the nine characters on the screen, 0x20 bytes */
typedef struct {
    s32 state;                          /* WALKER_ */
    s32 slot;                           /* number of the character, -1 = none */
    s16 x;                              /* middle of the feet */
    s16 y;
    s32 screen;
    s32 actor;                          /* place in CreditsTask.cast */
    s16 number;                         /* 0 to 8, nobody reads it */
    u8 pad16[2];
    s32 delay;                          /* 0, 60, 120 ... would be frames to start one after the other; nobody reads it */
    s32 unused1C;                       /* only set to 0 */
} CreditsWalker;

/* the task 0x020E63E4 */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    s32 state;                          /* 0x1c */
    s32 nextActor;                      /* 0x20: place in cast, begins again behind the last one; the player is not in this round */
    s32 castCount;                      /* 0x24 */
    CreditsActor *cast;                 /* 0x28 */
    CreditsWalker *walkers;             /* 0x2c */
    u8 textWindow;                      /* 0x30 */
    u8 pad31;
    s16 textX;                          /* 0x32: place of the text, follows the first walker */
    s16 textY;                          /* 0x34 */
    u8 pad36[2];
    s32 page;                           /* 0x38: place in gCreditsPages */
    s32 soundPlayed;                    /* 0x3c: 1 = SOUND_FIN was played */
    u8 nameWindow;                      /* 0x40 */
} CreditsTask;

/* MapAnimFile: what the file of a character says about the size of its picture */
typedef struct {
    u8 pad0[4];
    s16 halfWidth;
    s16 height;                         /* 0 = not given */
} CreditsAnimFile;

/* What Character_Get returns: MapCharacter of characters.c, only what is used here. Of the coordinates only the whole pixels. */
typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
    u8 pad8[2];
    s16 lastX;
    u8 padC[2];
    s16 lastY;
    u8 pad10[0x68];
    s16 animTime;                       /* 0x78 */
    u16 pose;                           /* 0x7a */
    u8 pad7C[0x18];
    CreditsAnimFile *anim;              /* 0x94 */
} CreditsCharacter;

typedef struct {
    s16 x;
    s16 y;
} CreditsPoint;

typedef struct {
    u16 text;                           /* number in CREDITS_TEXT_FILE, PAGE_END */
    u16 drawFlags;                      /* DRAW_ */
    u16 font;                           /* FONT_ */
    u16 flags;                          /* PAGE_ */
} CreditsPage;

void *Credits_GetTask(void);
void Credits_Init(CreditsTask *task);
void Credits_End(void);
void Credits_Task(void);
void Credits_UpdateWalker(CreditsTask *task, s32 number);
s32 Credits_IsWalkerAt(s32 screen, s32 slot, CreditsPoint point);
void Credits_GetWalkerCorner(s32 screen, s32 slot, s16 *corner);
void Credits_DrawPage(CreditsTask *task);
s32 Credits_ListCast(CreditsActor *cast);
void Credits_ShowName(CreditsTask *task, s32 actor, s32 number);

/* 0x0212FA28 The pages. Text 0 or 1 of the first one: "STAFF" for Dawn or Dusk, set by Credits_Start; the last one is "Fin".
 * aligned(4): the ROM enters the three loops of Credits_Task at their test, and Credits_DrawPage reads task->page again for each
 * argument */
CreditsPage gCreditsPages[43] __attribute__((aligned(4))) = {
    { 0, DRAW_WHITE, FONT_00, 0 }, { 2, DRAW_WHITE, FONT_00, 0 }, { 3, DRAW_WHITE, FONT_00, 0 },
    { 4, DRAW_WHITE, FONT_00, 0 }, { 5, DRAW_WHITE, FONT_00, 0 }, { 6, DRAW_WHITE, FONT_00, 0 },
    { 7, DRAW_WHITE, FONT_00, 0 }, { 8, DRAW_WHITE, FONT_00, 0 }, { 9, DRAW_WHITE, FONT_00, 0 },
    { 10, DRAW_WHITE, FONT_00, 0 }, { 11, DRAW_WHITE, FONT_00, 0 }, { 12, DRAW_WHITE, FONT_00, 0 },
    { 13, DRAW_WHITE, FONT_00, 0 }, { 14, DRAW_WHITE, FONT_00, 0 }, { 15, DRAW_WHITE, FONT_00, 0 },
    { 16, DRAW_WHITE, FONT_00, 0 }, { 17, DRAW_WHITE, FONT_00, 0 }, { 18, DRAW_WHITE, FONT_00, 0 },
    { 19, DRAW_WHITE, FONT_00, 0 }, { 20, DRAW_WHITE, FONT_00, 0 }, { 21, DRAW_WHITE, FONT_00, 0 },
    { 22, DRAW_WHITE, FONT_00, 0 }, { 23, DRAW_WHITE, FONT_00, 0 }, { 24, DRAW_WHITE, FONT_00, 0 },
    { 25, DRAW_WHITE, FONT_00, 0 }, { 26, DRAW_WHITE, FONT_00, 0 }, { 27, DRAW_WHITE, FONT_00, 0 },
    { 28, DRAW_WHITE, FONT_00, 0 }, { 31, DRAW_WHITE, FONT_00, 0 }, { 32, DRAW_WHITE, FONT_00, 0 },
    { 33, DRAW_WHITE, FONT_00, 0 }, { 34, DRAW_WHITE, FONT_00, 0 }, { 35, DRAW_WHITE, FONT_00, 0 },
    { 36, DRAW_WHITE, FONT_00, 0 }, { 37, DRAW_WHITE, FONT_00, 0 }, { 38, DRAW_WHITE, FONT_00, 0 },
    { 39, DRAW_WHITE, FONT_00, 0 }, { 40, DRAW_WHITE, FONT_00, 0 }, { 41, DRAW_WHITE, FONT_00, 0 },
    { 42, DRAW_WHITE, FONT_00, 0 }, { 43, DRAW_WHITE, FONT_00, 0 },
    { 44, DRAW_WHITE | DRAW_CENTERED, FONT_B01, PAGE_STOPS | PAGE_WAITS },
    { PAGE_END, DRAW_WHITE, FONT_00, 0 },
};

/* 0x021FA8D0 Number of the task, 0 = none */
u32 gCreditsTask;

/* 0x020E5F94 The task, or 0 */
void *Credits_GetTask(void)
{
    if (gCreditsTask != 0) {
        return Task_GetById(gCreditsTask);
    }
    return 0;
}

/* 0x020E5FB8 Starts the credits */
void Credits_Start(void)
{
    CreditsTask *task = Task_Create(Credits_Task, 0x110);

    task->onEnd = Credits_End;
    task->cast = 0;
    task->walkers = 0;
    task->textWindow = NO_WINDOW;
    task->textX = 0;
    task->textY = 0;
    task->page = 0;
    task->soundPlayed = 0;
    task->nameWindow = NO_WINDOW;
    if (Game_GetVersion() == VERSION_DUSK) {
        gCreditsPages[0].text = 1;
    } else {
        gCreditsPages[0].text = 0;
    }
    Credits_Init(task);
    gCreditsTask = Task_GetId(task);
}

/* 0x020E6044 Ends the task */
void Credits_Stop(void)
{
    if (gCreditsTask != 0) {
        Task_EndById(gCreditsTask);
    }
}

/* 0x020E6064 1 = the task is gone */
s32 Credits_IsOver(void)
{
    return gCreditsTask == 0;
}

/* 0x020E6080 1 = the last page has been shown; the task stays until Credits_Stop */
s32 Credits_AreAllShown(void)
{
    CreditsTask *task = Credits_GetTask();

    return task->state == STATE_DONE;
}

/* 0x020E609C Memory, list of the cast, fonts, the windows for the text and for the name, first page */
void Credits_Init(CreditsTask *task)
{
    WindowDesc textDesc;
    WindowDesc nameDesc;
    CreditsActor *cast;
    CreditsWalker *walkers;
    CreditsWalker *walker;
    s32 i;

    task->state = STATE_START_PAGE;
    task->nextActor = 0;
    task->castCount = 0;
    cast = HeapAlloc(CAST_MAX * sizeof(CreditsActor), 4);
    task->cast = cast;
    task->nextActor = CAST_FIRST_DIGIMON;
    task->castCount = Credits_ListCast(task->cast);
    walkers = HeapAlloc(WALKER_COUNT * sizeof(CreditsWalker), 4);
    task->walkers = walkers;
    for (i = 0; i < WALKER_COUNT; i++) {
        walker = &task->walkers[i];
        walker->state = WALKER_WALKS;
        walker->slot = NO_SLOT;
        walker->x = 192;
        walker->y = 128;
        walker->screen = SCREEN_MAIN;
        walker->actor = NO_ACTOR;
        walker->number = i;
        walker->delay = i * 60;
    }
    TextFile_OpenAndLoad(CREDITS_TEXT_FILE);
    Font_LoadMain(FONT_00, -1, 15);
    Font_LoadMain(FONT_DG, -1, 14);
    Font_LoadMain(FONT_B00, -1, 13);
    Font_LoadMain(FONT_B01, -1, 12);

    textDesc.flags = WINDOW_NO_FRAME;
    textDesc.x = 0;
    textDesc.y = 0;
    textDesc.graphic = 0;
    textDesc.graphicX = 0;
    textDesc.graphicY = 0;
    textDesc.textFill = 0;
    textDesc.frameFill = 0;
    textDesc.callback = 0;
    textDesc.width = 32;
    textDesc.height = 12;
    textDesc.textTiles = 0x180;
    textDesc.frameTiles = NO_TILES;
    textDesc.objTiles = NO_TILES;
    task->textWindow = Window_Open(&textDesc);
    task->page = 0;
    Credits_DrawPage(task);

    nameDesc.flags = WINDOW_EMPTY_FRAME | WINDOW_NO_TEXT;
    nameDesc.x = 0;
    nameDesc.y = 0;
    nameDesc.graphic = 0;
    nameDesc.graphicX = 0;
    nameDesc.graphicY = 0;
    nameDesc.textFill = 0;
    nameDesc.frameFill = 0;
    nameDesc.callback = 0;
    nameDesc.width = 12;
    nameDesc.height = 2;
    nameDesc.textTiles = NO_TILES;
    nameDesc.frameTiles = 0x18;
    nameDesc.objTiles = NO_TILES;
    task->nameWindow = Window_Open(&nameDesc);
    Credits_ShowName(task, NO_ACTOR, -1);
}

/* 0x020E62F8 End function of the task: takes that back */
void Credits_End(void)
{
    s32 i;
    CreditsTask *task = Task_GetCurrent();
    CreditsWalker *walker;

    for (i = 0; i < WALKER_COUNT; i++) {
        walker = &task->walkers[i];
        if (walker->slot != NO_SLOT) {
            Character_Remove(walker->screen, walker->slot);
            walker->slot = NO_SLOT;
        }
    }
    Window_Close(task->textWindow);
    Window_Close(task->nameWindow);
    if (task->walkers != 0) {
        HeapFree(task->walkers);
        task->walkers = 0;
    }
    if (task->cast != 0) {
        HeapFree(task->cast);
        task->cast = 0;
    }
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_B00);
    Font_ReleaseMain(FONT_B01);
    TextFile_Close();
    gCreditsTask = 0;
}

/* 0x020E63E4 For each page: puts nine walkers at the right edge, lets them walk out at the left one, takes them away */
void Credits_Task(void)
{
    s32 i;
    CreditsTask *task;
    CreditsWalker *walker;
    CreditsPoint touch;
    CreditsCharacter *character;
    s16 y;

    task = Task_GetCurrent();
    touch.x = Touch_GetX();
    touch.y = Touch_GetY();
    switch (task->state) {
    case STATE_START_PAGE:
        y = WALKERS_Y;
        for (i = 0; i < WALKER_COUNT; i++) {
            walker = &task->walkers[i];
            walker->x = i * 32 + SCREEN_WIDTH;
            walker->y = y;
            if (i == 0) {
                walker->actor = CAST_PLAYER;
            } else {
                walker->actor = task->nextActor;
                task->nextActor++;
                if (task->nextActor >= task->castCount) {
                    task->nextActor = CAST_FIRST_DIGIMON;
                }
            }
            walker->slot = Character_Create(walker->screen, task->cast[walker->actor].character, walker->x, walker->y, i);
            Character_TurnOff(walker->screen, walker->slot);
            Character_ActionOff(walker->screen, walker->slot);
            Character_SetMapPriority(walker->screen, walker->slot, 2);
            character = Character_Get(walker->screen, walker->slot);
            character->pose = task->cast[walker->actor].walkPose;
            character->animTime = 0;
            walker->unused1C = 0;
            walker->state = WALKER_WALKS;
        }
        task->textX = task->walkers->x;
        task->textY = 16;
        Background_SetScrollMain(0, task->textX * -1, task->textY * -1);        /* the ROM multiplies */
        task->state = STATE_WALK;
        return;
    case STATE_WALK:
        for (i = 0; i < WALKER_COUNT; i++) {
            Credits_UpdateWalker(task, i);
        }
        task->textX = task->walkers->x;
        task->textY = 12;
        if (task->textX < -SCREEN_WIDTH) {
            task->textX = -SCREEN_WIDTH;
        }
        if ((gCreditsPages[task->page].flags & PAGE_STOPS) && task->textX < 0) {
            task->textX = 0;
            if (task->soundPlayed == 0) {
                Sound_PlayEffect(SOUND_FIN);
                task->soundPlayed = 1;
            }
        }
        Background_SetScrollMain(0, task->textX * -1, task->textY * -1);
        if (task->walkers[WALKER_COUNT - 1].x < -32) {
            if (gCreditsPages[task->page].flags & PAGE_WAITS) {
                task->state = STATE_WAIT_FOR_PLAYER;
            } else {
                task->state = STATE_END_PAGE;
            }
        }
        return;
    case STATE_WAIT_FOR_PLAYER:
        if (Touch_IsHeld() == 0 && Keys_Held() == 0) {
            return;
        }
        task->state = STATE_END_PAGE;
        return;
    case STATE_END_PAGE:
        for (i = 0; i < WALKER_COUNT; i++) {
            walker = &task->walkers[i];
            Character_Remove(walker->screen, walker->slot);
            walker->slot = NO_SLOT;
        }
        task->state = STATE_NEXT_PAGE;
        return;
    case STATE_NEXT_PAGE:
        task->page++;
        if (gCreditsPages[task->page].text == PAGE_END) {
            task->state = STATE_DONE;
            return;
        }
        Credits_DrawPage(task);
        task->state = STATE_START_PAGE;
        return;
    case STATE_DONE:
        break;
    }
}

/* 0x020E676C One frame of a walker: one pixel to the left, or it stands still because the pen touches the screen */
void Credits_UpdateWalker(CreditsTask *task, s32 number)
{
    CreditsWalker *walker;
    CreditsCharacter *character;
    CreditsPoint touch;

    walker = &task->walkers[number];
    touch.x = Touch_GetX();
    touch.y = Touch_GetY();
    switch (walker->state) {
    case WALKER_WALKS:
        character = Character_Get(walker->screen, walker->slot);
        if (Touch_IsHeld() != 0) {
            character->pose = task->cast[walker->actor].standPose;
            character->animTime = 0;
            walker->state = WALKER_STANDS;
            return;
        }
        walker->x--;
        character->x = walker->x;
        character->y = walker->y;
        character->lastX = walker->x;
        character->lastY = walker->y;
        return;
    case WALKER_STANDS:
        character = Character_Get(walker->screen, walker->slot);
        if (Touch_IsHeld() == 0) {
            character->pose = task->cast[walker->actor].walkPose;
            character->animTime = 0;
            walker->state = WALKER_WALKS;
            Credits_ShowName(task, NO_ACTOR, -1);
            return;
        }
        if (Credits_IsWalkerAt(walker->screen, walker->slot, touch) != 1) {
            return;
        }
        character->pose = task->cast[walker->actor].touchedPose;
        character->animTime = 0;
        walker->state = WALKER_TOUCHED;
        Credits_ShowName(task, walker->actor, number);
        return;
    case WALKER_TOUCHED:
        character = Character_Get(walker->screen, walker->slot);
        if (Touch_IsHeld() == 0) {
            character->pose = task->cast[walker->actor].walkPose;
            character->animTime = 0;
            walker->state = WALKER_WALKS;
            Credits_ShowName(task, NO_ACTOR, -1);
            return;
        }
        if (Credits_IsWalkerAt(walker->screen, walker->slot, touch) != 0) {
            return;
        }
        character->pose = task->cast[walker->actor].standPose;
        character->animTime = 0;
        walker->state = WALKER_STANDS;
        Credits_ShowName(task, NO_ACTOR, -1);
        return;
    }
}

/* 0x020E69A0 1 = the point is inside the picture of the character */
s32 Credits_IsWalkerAt(s32 screen, s32 slot, CreditsPoint point)
{
    CreditsCharacter *character = Character_Get(screen, slot);
    s16 left;
    s16 top;
    s16 width;
    s32 height;

    if (character == 0) {
        left = 120;
        top = 88;
        width = 16;
        height = 16;
    } else {
        width = character->anim->halfWidth * 2;
        height = character->anim->height;
        if (height < 1) {
            height = PICTURE_HEIGHT;
        }
        left = character->x - width / 2;
        top = character->y - height;
    }
    if (point.x >= left && point.y >= top && point.x < left + width && point.y < top + height) {
        return 1;
    }
    return 0;
}

/* 0x020E6A4C Left and upper edge of the picture of the character */
void Credits_GetWalkerCorner(s32 screen, s32 slot, s16 *corner)
{
    CreditsCharacter *character = Character_Get(screen, slot);
    s16 left;
    s16 top;

    if (character == 0) {
        left = 0;
        top = 0;
    } else {
        s16 width = character->anim->halfWidth * 2;
        s32 height = character->anim->height;

        if (height < 1) {
            height = PICTURE_HEIGHT;
        }
        left = character->x - width / 2;
        top = character->y - height;
    }
    if (corner != 0) {
        corner[0] = left;
        corner[1] = top;
    }
}

/* 0x020E6AB8 Writes the text of the page into its window */
void Credits_DrawPage(CreditsTask *task)
{
    u16 *text;

    Window_FillText(task->textWindow, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    text = TextFile_GetText(gCreditsPages[task->page].text);
    Window_DrawText(task->textWindow, 0, 0, 32, 12, text, 0, gCreditsPages[task->page].font,
        gCreditsPages[task->page].drawFlags);
    Window_Redraw(task->textWindow);
}

/* 0x020E6B50 Lists who walks by: the player, then all own Digimon, or without any the species 0x61 to 0x88. A DigiEgg has only one
 * animation. Answer: how many */
s32 Credits_ListCast(CreditsActor *cast)
{
    s32 i;
    s32 count = 0;
    CreditsActor *actor;

    cast[count].character = Player_GetCharacter(1);
    cast[count].walkPose = POSE_WALK + POSE_LEFT;
    cast[count].standPose = 0x10;
    cast[count].touchedPose = 0x1a;
    cast[count].isDigimon = 0;
    cast[count].name = (u16 *)gSaveData.name;
    count++;
    if (gSaveData.digimon[0].id == 0) {
        for (i = 0; i < CAST_MAX; i++) {
            actor = &cast[count++];
            actor->character = Species_GetCharacter(i + FIRST_CAST_SPECIES);
            actor->walkPose = 0xf;
            actor->standPose = 0x10;
            actor->touchedPose = 0x11;
            actor->isDigimon = 1;
            actor->name = Species_GetName(i + FIRST_CAST_SPECIES);
            if (count >= CAST_MAX) {
                break;
            }
        }
        return count;
    }
    for (i = 0; i < MAX_DIGIMON; i++) {
        if (gSaveData.digimon[i].id != 0) {
            actor = &cast[count++];
            actor->character = Species_GetCharacter(gSaveData.digimon[i].species);
            actor->walkPose = 0xf;
            actor->standPose = 0x10;
            actor->touchedPose = 0x11;
            if (Digimon_GetFlags(&gSaveData.digimon[i]) & DIGIMON_MATCHING_EGG) {
                actor->walkPose = 0;
                actor->standPose = 0;
                actor->touchedPose = 0;
            }
            actor->isDigimon = 1;
            actor->name = Digimon_GetName(&gSaveData.digimon[i]);
            if (count >= CAST_MAX) {
                break;
            }
        }
    }
    return count;
}

/* 0x020E6CB4 Writes the name of an actor above the walker with this number; actor -1 only wipes the last one */
void Credits_ShowName(CreditsTask *task, s32 actor, s32 number)
{
    CreditsWalker *walker;
    s16 corner[2];

    Window_FillFrame(task->nameWindow, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_Redraw(task->nameWindow);
    if (actor < 0) {
        return;
    }
    walker = task->walkers + number;
    Credits_GetWalkerCorner(walker->screen, walker->slot, corner);
    corner[1] = NAME_Y;
    corner[0] -= 40;
    Background_SetScrollMain(2, -corner[0], corner[1]);
    Window_DrawFrameText(task->nameWindow, 0, 0, 12, 2, task->cast[actor].name, 0,
        task->cast[actor].isDigimon == 0 ? FONT_00 : FONT_DG, DRAW_WHITE | DRAW_CENTERED);
}
