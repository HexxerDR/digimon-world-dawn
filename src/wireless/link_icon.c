/* arm9 0x020D8DB8-0x020D90A0, 7 functions: LinkIcon_, the icon that shows how good the wireless connection is.
 * The order of the data shows that this is a file of its own: 0x40 bytes of local_connection.c stand before 2 and 6. */
#include "types.h"
#include "shared/engine.h"
#include "shared/sprites.h"
#include "shared/wireless.h"

/* ---- constants ---- */

enum {
    IMAGE_WIFI = 0x211,
    IMAGE_LOCAL = 0x215,

    LEVEL_BEST = 3,             /* Session_GetLinkLevel answers 0 to 3 */
    NO_SPRITE = -1
};

/* gLinkIcon */
enum {
    ICON_IS_LOCAL = 0,          /* the image of the last icon: 0 = IMAGE_WIFI, 1 = IMAGE_LOCAL */
    ICON_TASK = 1               /* number of the task, 0 = none */
};

/* ---- types ---- */

/* the task LinkIcon_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    u32 flags;                  /* 0x1c: LINK_ICON_ */
    s32 corner;                 /* 0x20: row of gLinkIconPlaces */
    s32 palette;                /* 0x24: number of the palette * 16 + its row */
    s32 unused28;               /* only set to 0 */
    s32 unused2c;
    s32 sprite;                 /* 0x30: or NO_SPRITE */
} LinkIconTask;

/* ---- the functions of this file ---- */

LinkIconTask *LinkIcon_GetTask(void);
void LinkIcon_CreateSprite(LinkIconTask *task);
void LinkIcon_Task(void);

/* ---- tables and variables ---- */

/* 0x021F8188 ICON_IS_LOCAL, ICON_TASK */
s32 gLinkIcon[2];

/* 0x0212ED10 x, y of LINK_ICON_BOTTOM_RIGHT and LINK_ICON_TOP_RIGHT */
s16 gLinkIconPlaces[2][2] = {
    { 240, 176 },
    { 240, 0 },
};

/* ---- functions ---- */

/* 0x020D8DB8 The task, 0 = none */
LinkIconTask *LinkIcon_GetTask(void)
{
    if (gLinkIcon[ICON_TASK] != 0) {
        return Task_GetById(gLinkIcon[ICON_TASK]);
    }
    return 0;
}

/* 0x020D8DDC Makes the icon. flags: LINK_ICON_SUB and the others; corner: LINK_ICON_BOTTOM_RIGHT, LINK_ICON_TOP_RIGHT; palette: number *
 * 16 + row */
void LinkIcon_Create(s32 flags, s32 corner, s32 palette)
{
    LinkIconTask *task = Task_Create(LinkIcon_Task, 0x102);

    task->onEnd = 0;
    if (corner >= LINK_ICON_TOP_RIGHT) {
        corner = LINK_ICON_TOP_RIGHT;
    } else if (corner <= LINK_ICON_BOTTOM_RIGHT) {
        corner = LINK_ICON_BOTTOM_RIGHT;
    }
    task->flags = flags;
    task->corner = corner;
    task->palette = palette;
    task->sprite = NO_SPRITE;
    task->unused28 = 0;
    LinkIcon_CreateSprite(task);
    gLinkIcon[ICON_TASK] = Task_GetId(task);
}

/* 0x020D8E5C Shows the icon again */
void LinkIcon_MakeVisible(void)
{
    LinkIconTask *task = LinkIcon_GetTask();

    if (task != NULL && task->sprite >= 0) {
        Sprite_ClearFlags((task->flags & LINK_ICON_SUB) == 0, task->sprite, SPRITE_HIDDEN);
    }
}

/* 0x020D8E94 Hides the icon */
void LinkIcon_MakeInvisible(void)
{
    LinkIconTask *task = LinkIcon_GetTask();

    if (task != NULL && task->sprite >= 0) {
        Sprite_SetFlags((task->flags & LINK_ICON_SUB) == 0, task->sprite, SPRITE_HIDDEN);
    }
}

/* 0x020D8ECC Deletes the icon with its task */
void LinkIcon_Delete(void)
{
    LinkIconTask *task = LinkIcon_GetTask();

    if (task == NULL) {
        return;
    }
    if (task->sprite >= 0) {
        Sprite_Delete((task->flags & LINK_ICON_SUB) == 0, task->sprite);
        task->sprite = NO_SPRITE;
    }
    Task_EndById(gLinkIcon[ICON_TASK]);
    gLinkIcon[ICON_TASK] = 0;
}

/* 0x020D8F24 Makes the sprite; the image follows from the flags */
void LinkIcon_CreateSprite(LinkIconTask *task)
{
    u32 flags = task->flags;
    s32 paletteAndRow = task->palette;
    u16 palette = paletteAndRow / 16;
    u16 paletteRow = paletteAndRow % 16;
    u16 image;

    if ((flags & LINK_ICON_SAME) != 0) {
        if (gLinkIcon[ICON_IS_LOCAL] == 0) {
            image = IMAGE_WIFI;
        } else {
            image = IMAGE_LOCAL;
        }
    } else if ((flags & LINK_ICON_WIFI) != 0) {
        image = IMAGE_WIFI;
    } else {
        image = IMAGE_LOCAL;
    }
    if (image == IMAGE_WIFI) {
        gLinkIcon[ICON_IS_LOCAL] = 0;
    } else {
        gLinkIcon[ICON_IS_LOCAL] = 1;
    }
    task->sprite = Sprite_Create((task->flags & LINK_ICON_SUB) == 0, image, gLinkIconPlaces[task->corner][0],
                                 gLinkIconPlaces[task->corner][1], palette, paletteRow);
    Sprite_SetPriority((task->flags & LINK_ICON_SUB) == 0, task->sprite, 0);
    Sprite_SetOrder((task->flags & LINK_ICON_SUB) == 0, task->sprite, 0);
    Sprite_SetAnim((task->flags & LINK_ICON_SUB) == 0, task->sprite, 0, ANIM_FOREVER);
}

/* 0x020D9050 The task: the animation follows the link level of the session */
void LinkIcon_Task(void)
{
    LinkIconTask *task = Task_GetCurrent();
    s32 level = Session_GetLinkLevel();

    if (level >= LEVEL_BEST) {
        level = LEVEL_BEST;
    } else if (level <= 0) {
        level = 0;
    }
    Sprite_SetAnim((task->flags & LINK_ICON_SUB) == 0, task->sprite, level, ANIM_FOREVER);
}
