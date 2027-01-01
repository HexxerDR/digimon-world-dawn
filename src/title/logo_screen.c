/* arm9 0x020E6DA8-0x020E706C, 8 functions: LogoScreen_, a picture on the main screen: the logo of the game before a sky with floating
 * islands, clouds and stars. The script commands 378 and 379 open and close it. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/save.h"
#include "shared/sprites.h"
#include "shared/title.h"

/* LogoScreenTask.state */
enum {
    STATE_FADE_IN = 0,
    STATE_OPEN = 10,
    STATE_FADE_OUT = 20
};

enum {
    BG_SKY = 2,                 /* backgrounds of the main screen */
    BG_FRAME = 3,               /* the picture dm_w, six rows at the upper edge: the red corners of a frame */
    GRAPHICS_SKY = 0x110,       /* dm_sky */
    GRAPHICS_FRAME = 0x111,
    SPRITE_COUNT = 14,
    SPRITE_LOGO = 0             /* place in gLogoScreenSprites */
};

/* the task 0x020E6FE4 */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    s32 state;
    s32 shallClose;             /* 1 = LogoScreen_Close was called */
    u16 skyTile;                /* first tiles of the two backgrounds */
    u16 frameTile;
    s32 sprites;                /* group of sprites, -1 = none */
} LogoScreenTask;

void *LogoScreen_GetTask(void);
void LogoScreen_Init(LogoScreenTask *task);
void LogoScreen_End(void);
void LogoScreen_Task(void);

/* 0x0212FB80 The logo, the two emblems, the islands, four clouds, seven stars */
SpriteEntry gLogoScreenSprites[SPRITE_COUNT] = {
    { 0x1c6, 0x80, 0x60, 0, 0, 0, 0, 0, -1, 0 },
    { 0x1c8, 0x80, 0x60, 3, 0, 0, 0, 0, -1, 0 },
    { 0x1c3, 0x80, 0x60, 5, 0, 0, 3, 0, -1, 0 },
    { 0x1c4, 0x18, 0x70, 8, 0, 0, 3, 0, -1, 0 },
    { 0x1c4, 0x50, 0x20, 8, 0, 0, 3, 1, -1, 0 },
    { 0x1c4, 0, 0x3c, 8, 0, 0, 3, 1, -1, 0 },
    { 0x1c4, 0x38, 0x54, 8, 0, 0, 3, 2, -1, 0 },
    { 0x1c5, 0xf0, 0x38, 9, 0, 0, 3, 0, -1, 0 },
    { 0x1c5, 0xc0, 0x60, 9, 0, 0, 3, 1, -1, 0 },
    { 0x1c5, 0xf8, 0x70, 9, 0, 0, 3, 2, -1, 0 },
    { 0x1c5, 0xe8, 0x98, 9, 0, 0, 3, 3, -1, 0 },
    { 0x1c5, 0x98, 0xb0, 9, 0, 0, 3, 4, -1, 0 },
    { 0x1c5, 0xe0, 0x40, 9, 0, 0, 3, 4, -1, 0 },
    { 0x1c5, 0xc8, 0x90, 9, 0, 0, 3, 5, -1, 0 },
};

/* 0x021FA8D4 Number of the task, 0 = none */
u32 gLogoScreenTask;

/* 0x020E6DA8 The task, or 0 */
void *LogoScreen_GetTask(void)
{
    if (gLogoScreenTask != 0) {
        return Task_GetById(gLogoScreenTask);
    }
    return 0;
}

/* 0x020E6DCC Opens the picture and fades it in */
void LogoScreen_Open(void)
{
    LogoScreenTask *task = Task_Create(LogoScreen_Task, 0x110);
    task->onEnd = LogoScreen_End;
    task->shallClose = 0;
    LogoScreen_Init(task);
    gLogoScreenTask = Task_GetId(task);
}

/* 0x020E6E14 1 = the picture is there, faded in, and nobody has closed it */
s32 LogoScreen_IsOpen(void)
{
    LogoScreenTask *task = LogoScreen_GetTask();

    if (task == NULL) {
        return 0;
    }
    if (task->shallClose == 1) {
        return 0;
    }
    if (Screen_IsFading(SCREEN_MAIN) != 1) {
        return 1;
    }
    return 0;
}

/* 0x020E6E50 Lets the task fade out and end */
void LogoScreen_Close(void)
{
    LogoScreenTask *task = LogoScreen_GetTask();
    if (task != NULL) {
        task->shallClose = 1;
    }
}

/* 0x020E6E68 1 = the picture is gone */
s32 LogoScreen_IsClosed(void)
{
    return gLogoScreenTask == 0;
}

/* 0x020E6E84 Loads the two backgrounds and makes the sprites; the logo is half transparent */
void LogoScreen_Init(LogoScreenTask *task)
{
    u8 frame[24];
    u8 sky[24];
    s32 logo;

    task->state = STATE_FADE_IN;
    Screen_ClearMain();
    Screen_SetMode(0x11);
    Background_LoadForFrame(GRAPHICS_SKY, sky);
    task->skyTile = Background_ShowMain(sky, BG_SKY, 0xffff, 0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
    Background_LoadForFrame(GRAPHICS_FRAME, frame);
    task->frameTile = Background_ShowMain(frame, BG_FRAME, 0xffff, 6, 0, 0, SCREEN_TILES_X, 6, 0, 0);
    task->sprites = -1;
    task->sprites = SpriteGroup_Create(gLogoScreenSprites, SPRITE_COUNT, 0, GROUP_SCREEN_MAIN);
    logo = SpriteGroup_GetSprite(task->sprites, SPRITE_LOGO);
    if (logo >= 0) {
        Sprite_SetTranslucentMain(logo);
    }
    Screen_FadeIn(SCREEN_MAIN, 0, 4);
    Blend_SetLevelMain(0, 50);
}

/* 0x020E6F90 End function of the task: takes that back */
void LogoScreen_End(void)
{
    LogoScreenTask *task = Task_GetCurrent();

    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
        task->sprites = -1;
    }
    Video_FreeTilesMain(BG_FRAME, task->frameTile);
    Video_FreeTilesMain(BG_SKY, task->skyTile);
    Screen_ClearMain();
    gLogoScreenTask = 0;
}

/* 0x020E6FE4 Waits for LogoScreen_Close, then fades out */
void LogoScreen_Task(void)
{
    LogoScreenTask *task = Task_GetCurrent();

    switch (task->state) {
    case STATE_FADE_IN:
        if (Screen_IsFading(SCREEN_MAIN) != 1) {
            task->state = STATE_OPEN;
        }
        break;
    case STATE_OPEN:
        if (task->shallClose == 0) {
            return;
        }
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        task->state = STATE_FADE_OUT;
        break;
    case STATE_FADE_OUT:
        if (Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Task_End(Task_GetCurrent());
        break;
    }
}
