/* arm9 0x020E706C-0x020E7614, 15 functions: LinkTitle_, the background and the two labels on the main screen of the access counter: above
 * the kind of the connection ("Wireless Communications", "Nintendo WFC"), beneath it what is done over it ("Battle", "Trade Digimon"
 * ...). At the end two functions that open and close the windows of the task of access_counter.c. Only that file calls the two, but they
 * use no variable, so the data does not show whether they belong here or there: the file may really end at 0x020E7518. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/sprites.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* LinkTitleTask.shown: how many labels are on the screen */
enum {
    SHOWN_NOTHING = 0,
    SHOWN_CONNECTION = 1,
    SHOWN_BOTH = 2
};

/* labels of gLinkTitleScript */
enum {
    LABEL_NOTHING = 0,          /* both go out at the lower edge */
    LABEL_CONNECTION = 1,       /* the first one in the middle */
    LABEL_BOTH = 2,             /* the first one goes up, the second one comes in beneath it */
    LABEL_BOTH_AT_ONCE = 3
};

/* places in gLinkTitleSprites */
enum {
    SPRITE_CONNECTION = 0,
    SPRITE_JOB = 1
};

enum {
    GRAPHICS_ACCESS_COUNTER = 0x71,     /* m_acs_bg */
    IMAGE_LINK_LABELS = 0x262,          /* the words of LINK_TITLE_, see gLinkTitleAnims */
    TITLE_BG = 0,                       /* the background that shows it */
    HELP_GRAPHIC_ROW = 7                /* the row of the window's graphic from which the frame of the help line is taken */
};

/* ---- types ---- */

/* the task LinkTitle_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 palette;              /* 0x1c: palette of the background, 2 is added */
    s32 spritePalette;          /* 0x20: added to the palettes of the sprites */
    s32 shown;                  /* 0x24: SHOWN_ */
    s32 connection;             /* 0x28: LINK_TITLE_ */
    s32 job;                    /* 0x2c: LINK_TITLE_ */
    s32 sprites;                /* 0x30: group of sprites, -1 = none */
    u16 firstTile;              /* 0x34: of the background */
    s32 hasBackground;          /* 0x38 */
} LinkTitleTask;

/* AccessCounterTask of access_counter.c, only the members used here */
typedef struct {
    u8 pad0[0x24];
    s32 mainSprites;            /* 0x24: groups of sprites, -1 = none */
    u8 pad28[4];
    s32 subSprites;             /* 0x2c */
    u8 pad30[0xc];
    s8 helpGraphic;             /* 0x3c */
    u8 helpWindow;              /* 0x3d */
} AccessCounterView;

/* ---- the functions of this file ---- */

void *LinkTitle_GetTask(void);
void LinkTitle_Init(LinkTitleTask *task);
void LinkTitle_End(void);
void LinkTitle_Task(void);

/* ---- tables and variables ---- */

/* 0x0212FC60 Animation of IMAGE_LINK_LABELS for each LINK_TITLE_. The odd ones, 1 to 19, are the same labels as chosen ones of a menu */
u8 gLinkTitleAnims[LINK_TITLE_COUNT] = { 1, 0, 2, 4, 6, 8, 10, 12, 14, 16, 18 };

/* 0x0212FC6C The two labels, beneath the lower edge at first */
SpriteEntry gLinkTitleSprites[2] = {
    { IMAGE_LINK_LABELS, 128, 200, 0, 0, 0, 0, 0, ANIM_FOREVER, 0 },
    { IMAGE_LINK_LABELS, 128, 232, 0, 0, 0, 0, 2, ANIM_FOREVER, 0 },
};

/* 0x0212FC8C Script of the labels */
s16 gLinkTitleScript[54] = {
    SPRITE_CMD_LABEL, LABEL_NOTHING,
    SPRITE_CMD_MOVE_Y, SPRITE_CONNECTION, 200, MOVE_HALFWAY, 0,
    SPRITE_CMD_MOVE_Y, SPRITE_JOB, 232, MOVE_HALFWAY, 0,
    SPRITE_CMD_STOP,
    SPRITE_CMD_LABEL, LABEL_CONNECTION,
    SPRITE_CMD_MOVE_Y, SPRITE_CONNECTION, 136, MOVE_HALFWAY, 0,
    SPRITE_CMD_MOVE_Y, SPRITE_JOB, 200, MOVE_HALFWAY, 0,
    SPRITE_CMD_STOP,
    SPRITE_CMD_LABEL, LABEL_BOTH,
    SPRITE_CMD_MOVE_Y, SPRITE_CONNECTION, 104, MOVE_HALFWAY, 0,
    SPRITE_CMD_MOVE_Y, SPRITE_JOB, 136, MOVE_HALFWAY, 0,
    SPRITE_CMD_STOP,
    SPRITE_CMD_LABEL, LABEL_BOTH_AT_ONCE,
    SPRITE_CMD_MOVE_Y, SPRITE_CONNECTION, 104, MOVE_AT_ONCE, 0,
    SPRITE_CMD_MOVE_Y, SPRITE_JOB, 136, MOVE_AT_ONCE, 0,
    SPRITE_CMD_STOP,
    SPRITE_CMD_END, 0,
};

/* 0x021FA8D8 Number of the task, 0 = none */
u32 gLinkTitleTask;

/* ---- functions ---- */

/* 0x020E706C The task, or 0 */
void *LinkTitle_GetTask(void)
{
    if (gLinkTitleTask != 0) {
        return Task_GetById(gLinkTitleTask);
    }
    return 0;
}

/* 0x020E7090 Shows the background; the labels wait outside the screen */
void LinkTitle_Start(s32 palette, s32 spritePalette)
{
    LinkTitleTask *task = Task_Create(LinkTitle_Task, 0x110);

    task->onEnd = LinkTitle_End;
    task->shown = SHOWN_NOTHING;
    task->palette = palette;
    task->spritePalette = spritePalette;
    task->connection = LINK_TITLE_NONE;
    task->job = LINK_TITLE_NONE;
    task->sprites = -1;
    task->firstTile = 0;
    task->hasBackground = 0;
    LinkTitle_Init(task);
    gLinkTitleTask = Task_GetId(task);
}

/* 0x020E7100 Ends the task */
void LinkTitle_Stop(void)
{
    if (gLinkTitleTask != 0) {
        Task_EndById(gLinkTitleTask);
    }
}

/* 0x020E7120 1 = the task is gone */
s32 LinkTitle_IsOver(void)
{
    return gLinkTitleTask == 0;
}

/* 0x020E713C Lets the first label come in. connection: LINK_TITLE_LOCAL or LINK_TITLE_WIFI */
void LinkTitle_ShowConnection(s32 connection)
{
    LinkTitleTask *task = LinkTitle_GetTask();

    if (task == 0) {
        return;
    }
    task->connection = connection;
    switch (task->shown) {
    case SHOWN_NOTHING:
        SpriteGroup_RunLabel(task->sprites, LABEL_CONNECTION);
        task->shown = SHOWN_CONNECTION;
        break;
    case SHOWN_CONNECTION:
    case SHOWN_BOTH:
        break;
    }
    if (task->connection > LINK_TITLE_NONE && task->connection < LINK_TITLE_COUNT) {
        SpriteGroup_SetAnim(task->sprites, SPRITE_CONNECTION, gLinkTitleAnims[task->connection], ANIM_FOREVER);
    }
    if (task->job > LINK_TITLE_NONE && task->job < LINK_TITLE_COUNT) {
        SpriteGroup_SetAnim(task->sprites, SPRITE_JOB, gLinkTitleAnims[task->job], ANIM_FOREVER);
    }
}

/* 0x020E71E0 Lets the labels go out */
void LinkTitle_Hide(void)
{
    LinkTitleTask *task = LinkTitle_GetTask();

    if (task == 0 || task->shown == SHOWN_NOTHING) {
        return;
    }
    switch (task->shown) {
    case SHOWN_CONNECTION:
        SpriteGroup_RunLabel(task->sprites, LABEL_NOTHING);
        task->shown = SHOWN_NOTHING;
        break;
    case SHOWN_BOTH:
        SpriteGroup_RunLabel(task->sprites, LABEL_NOTHING);
        task->shown = SHOWN_NOTHING;
        break;
    }
}

/* 0x020E723C Lets the second label come in beneath the first one. job: LINK_TITLE_BATTLE and higher */
void LinkTitle_ShowJob(s32 job)
{
    LinkTitleTask *task = LinkTitle_GetTask();

    if (task == 0) {
        return;
    }
    task->job = job;
    switch (task->shown) {
    case SHOWN_NOTHING:
    case SHOWN_CONNECTION:
        SpriteGroup_RunLabel(task->sprites, LABEL_BOTH);
        task->shown = SHOWN_BOTH;
        break;
    case SHOWN_BOTH:
        break;
    }
    if (task->connection > LINK_TITLE_NONE && task->connection < LINK_TITLE_COUNT) {
        SpriteGroup_SetAnim(task->sprites, SPRITE_CONNECTION, gLinkTitleAnims[task->connection], ANIM_FOREVER);
    }
    if (task->job > LINK_TITLE_NONE && task->job < LINK_TITLE_COUNT) {
        SpriteGroup_SetAnim(task->sprites, SPRITE_JOB, gLinkTitleAnims[task->job], ANIM_FOREVER);
    }
}

/* 0x020E72E0 Lets the second label go out again */
void LinkTitle_HideJob(void)
{
    LinkTitleTask *task = LinkTitle_GetTask();
    s32 shown;

    if (task == 0) {
        return;
    }
    shown = task->shown;
    if (shown == SHOWN_NOTHING) {
        return;
    }
    if (shown == SHOWN_CONNECTION) {
        return;
    }
    if (shown == SHOWN_BOTH) {
        SpriteGroup_RunLabel(task->sprites, LABEL_CONNECTION);
        task->shown = SHOWN_CONNECTION;
    }
}

/* 0x020E731C Both labels at once, without a movement */
void LinkTitle_ShowBoth(s32 connection, s32 job)
{
    LinkTitleTask *task = LinkTitle_GetTask();

    if (task == 0) {
        return;
    }
    task->connection = connection;
    task->job = job;
    SpriteGroup_RunLabel(task->sprites, LABEL_BOTH_AT_ONCE);
    task->shown = SHOWN_BOTH;
    if (task->connection > LINK_TITLE_NONE && task->connection < LINK_TITLE_COUNT) {
        SpriteGroup_SetAnim(task->sprites, SPRITE_CONNECTION, gLinkTitleAnims[task->connection], ANIM_FOREVER);
    }
    if (task->job > LINK_TITLE_NONE && task->job < LINK_TITLE_COUNT) {
        SpriteGroup_SetAnim(task->sprites, SPRITE_JOB, gLinkTitleAnims[task->job], ANIM_FOREVER);
    }
}

/* 0x020E73B0 Takes the background away, the labels stay */
void LinkTitle_RemoveBackground(void)
{
    LinkTitleTask *task = LinkTitle_GetTask();

    if (task != 0 && task->hasBackground == 1) {
        Video_FreeTilesMain(TITLE_BG, task->firstTile);
        Background_FillMain(TITLE_BG, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        task->hasBackground = 0;
    }
}

/* 0x020E7414 Loads the background, makes the labels and gives them their script */
void LinkTitle_Init(LinkTitleTask *task)
{
    u8 graphics[0x18];

    task->shown = SHOWN_NOTHING;
    Background_LoadForFrame(GRAPHICS_ACCESS_COUNTER, graphics);
    task->firstTile = Background_ShowMain(graphics, TITLE_BG, NEW_TILES, task->palette + 2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
    task->hasBackground = 1;
    task->sprites = SpriteGroup_Create(gLinkTitleSprites, 2, task->spritePalette, GROUP_SCREEN_MAIN);
    SpriteGroup_SetScript(task->sprites, gLinkTitleScript);
}

/* 0x020E74B4 End function of the task: takes that back */
void LinkTitle_End(void)
{
    LinkTitleTask *task = Task_GetCurrent();

    if (task->hasBackground == 1) {
        Video_FreeTilesMain(TITLE_BG, task->firstTile);
        task->hasBackground = 0;
    }
    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
        task->sprites = -1;
    }
    gLinkTitleTask = 0;
}

/* 0x020E750C Does nothing; the task only keeps the labels */
void LinkTitle_Task(void)
{
    Task_GetCurrent();
}

/* 0x020E7518 Opens the window at the upper edge of the sub screen in which the menus of the access counter explain the chosen row */
void AccessCounter_OpenHelpLine(void *counter)
{
    AccessCounterView *task = counter;
    WindowDesc desc;

    task->helpGraphic = WindowGraphic_LoadSub(100, NEW_TILES, 7);
    desc.flags = WINDOW_SUB;
    desc.x = 0;
    desc.y = -1;
    desc.graphic = task->helpGraphic;
    desc.graphicX = 0;
    desc.graphicY = HELP_GRAPHIC_ROW;
    desc.width = SCREEN_TILES_X;
    desc.height = 5;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 60;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->helpWindow = Window_Open(&desc);
}

/* 0x020E75A8 Closes that window and takes the sprites of the two menus away */
void AccessCounter_FreePanels(void *counter)
{
    AccessCounterView *task = counter;

    if (task->helpWindow != NO_WINDOW) {
        Window_Close(task->helpWindow);
        task->helpWindow = NO_WINDOW;
    }
    if (task->helpGraphic >= 0) {
        Graphic_Release(task->helpGraphic);
        task->helpGraphic = -1;
    }
    if (task->mainSprites >= 0) {
        SpriteGroup_Delete(task->mainSprites);
        task->mainSprites = -1;
    }
    if (task->subSprites >= 0) {
        SpriteGroup_Delete(task->subSprites);
        task->subSprites = -1;
    }
}
