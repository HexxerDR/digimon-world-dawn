/* arm9 0x020C9FC0-0x020CB754: the map on which the player chooses a destination.
 * .rodata 0x0211BDB4-0x0211C03C, .data 0x0212CDCC-0x0212CE80, .bss 0x021F7C20-0x021F7C24 */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/digimon_tables.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/maps.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

enum {
    PLACES = 21,                /* rows of sDestinations */
    INFO_WINDOWS = 2,           /* DestInfo.windows */
    FAMILY_ICONS = 8,
    SCROLL_EDGE = 32            /* the map scrolls when the cursor is so near the left or right edge of the screen, in pixels */
};

/* rows of sDestInfoSprites */
enum {
    INFO_SPRITE_NEW = 2,
    INFO_SPRITE_FAMILIES = 3    /* the first of FAMILY_ICONS */
};

/* texts of sDestMapTexts */
enum {
    DEST_TEXT_CHOOSE = 0,
    DEST_TEXT_RETURN = 1,       /* "Return to ...?" */
    DEST_TEXT_MOVE = 2,         /* "Move to ...?" */
    DEST_TEXT_SPECIES = 3
};

/* places of sDestinations with something special */
enum {
    PLACE_SUNSHINE_CITY = 0,    /* the home of the player in the Dawn version */
    PLACE_DARKMOON_CITY = 1,    /* in the Dusk version */
    PLACE_MARKED_1 = 5,         /* these two have a mark of their own on the map */
    PLACE_MARKED_2 = 20
};

/* DestMapTask.step */
enum {
    DEST_OPEN = 0,
    DEST_FADE_IN = 5,
    DEST_CHOOSE = 10,
    DEST_ASK = 20,              /* "Move to ...?" */
    DEST_ANSWER = 30,
    DEST_FADE_OUT = 40,
    DEST_WAIT_FADE = 50,
    DEST_CLOSE = 60
};

/* what the player does on the map in this frame, in DestView_Update */
enum {
    VIEW_MOVES = 1,            /* the cursor goes to the target */
    VIEW_SCROLLS = 2,          /* the map may scroll when the cursor is near its edge */
    VIEW_CHOOSES = 4
};

/* ---- types ---- */

/* one place on the map, 0x18 bytes */
typedef struct MapPlace {
    s16 x;                  /* in tiles */
    s16 y;
    u8 families;            /* 0x04: bit n = Digimon of the FAMILY_... n live there */
    u8 pad5;
    s16 picture;            /* 0x06: sprite */
    s16 name;               /* 0x08: text of gPlaceNames */
    s16 flagOpen;           /* 0x0a: event flag, the place can be chosen */
    s16 flagVisited;        /* 0x0c: event flag, else the place is shown as new */
    s16 unreadE;            /* 0x0e: a third event flag, by its row of numbers; nobody reads it */
    s16 map;                /* 0x10: where the player arrives: number of the map and of the area on it */
    s16 area;
    s16 otherMap;           /* 0x14: guess: a second way in; the callers leave it out */
    s16 otherArea;
} MapPlace;

/* texts for Text_Get */
typedef struct MapTexts {
    u32 offset[4];
    u16 text[64];
} MapTexts;

typedef struct PanelWindow {
    s8 graphic;             /* -1 = none */
    u8 id;                  /* NO_WINDOW */
} PanelWindow;

/* the sub screen, which is the upper one here: name, picture and families of the place under the cursor */
typedef struct DestInfo {
    s32 picture;            /* 0x00: sprite or -1 */
    s16 place;              /* 0x04: to be shown, -1 = none */
    s16 shown;              /* 0x06: the one that is shown */
    u8 families;            /* 0x08 */
    u8 isNew;               /* 0x09 */
    u8 pada[2];
    PanelWindow windows[INFO_WINDOWS]; /* 0x0c: the frame with its headings, the name */
    s32 sprites;            /* 0x10: sprite group */
} DestInfo;

typedef struct Pos16 {
    s16 x;
    s16 y;
} Pos16;

/* the main screen with the map, 0xa0 bytes. All sprites: -1 = none */
typedef struct DestView {
    s16 scroll;             /* 0x00: what is added to x on the map to get x on the screen */
    s16 scrollMin;          /* 0x02 */
    s16 scrollMax;          /* 0x04 */
    u8 pad6[2];
    s32 placeSprites[PLACES];       /* 0x08 */
    u8 open[PLACES];        /* 0x5c: the place can be chosen */
    u8 pad71[3];
    s32 cursorSprite;       /* 0x74 */
    Pos16 cursor;           /* 0x78: on the map */
    s32 arrowSprites[2];    /* 0x7c: there is more of the map on the left, on the right */
    s32 markSprites[2];     /* 0x84: at PLACE_MARKED_1 and PLACE_MARKED_2 */
    s32 centerSprite;       /* 0x8c: a translucent picture in the middle of the screen; which one is not known */
    s32 goalSprite;         /* 0x90: the mark at the goal */
    s16 goal;               /* 0x94: the place that DestMap_Start got, -1 = none */
    s16 hover;              /* 0x96: place under the cursor, -1 = none */
    s16 snapped;            /* 0x98: the place that the cursor was put on */
    s16 moveTo;             /* 0x9a: the cursor goes to this place by itself (B: home), -1 = no */
    s32 silent;             /* 0x9c: 1 = no sound when the cursor reaches the next place */
} DestView;

typedef struct DestMapTask {
    void (*update)(void);
    u8 pad4[0xc];
    void (*end)(void);      /* 0x10 */
    u8 pad14[8];
    s32 step;               /* 0x1c: DEST_... */
    s32 goal;               /* 0x20 */
    DestInfo info;          /* 0x24 */
    DestView view;          /* 0x38 */
} DestMapTask;

/* ---- the functions of this file ---- */

void DestMap_Init(void);
void DestMap_SetUpScreens(void);
void DestMap_End(void);
void DestMap_Task(void);
void DestInfo_Open(DestInfo *info);
void DestInfo_Update(DestInfo *info);
void DestInfo_Close(DestInfo *info);
void DestView_Open(DestView *view, s32 goal);
s32 DestView_Update(DestView *view);
void DestView_Close(DestView *view);
s32 Sprite_ChangeAnimMain(s32 sprite, s32 anim, s32 always);
s16 DestView_FindPlaceAt(DestView *view, s16 x, s16 y);

/* ---- tables and variables ---- */

/* 0x0211BDB4 0 "Choose your destination", 1 "Return to ...?", 2 "Move to ...?", 3 "Species living" */
static const MapTexts sDestMapTexts = {
    { 16, 64, 90, 112 },
    {
        34, 65, 72, 72, 76, 62, 0, 82, 72, 78, 75, 0, 61, 62, 76, 77, 66, 71, 58, 77, 66, 72, 71, 0xffff,
        49, 62, 77, 78, 75, 71, 0, 77, 72, 0, 0xfff0, 20, 0xffff,
        44, 72, 79, 62, 0, 77, 72, 0, 0xfff0, 20, 0xffff,
        50, 73, 62, 60, 66, 62, 76, 0, 69, 66, 79, 66, 71, 64, 0xffff
    }
};

/* 0x0211BE44 the places. aligned(4) because the ROM enters every loop of the functions that use it with a jump to its test and keeps the
 * offset of the field out of the literal */
static const MapPlace sDestinations[PLACES] __attribute__((aligned(4))) = {
    { 32, 6, 85, 0, 402, 0, 3250, 3271, 3292, 248, 19, 306, 0 },
    { 34, 6, 170, 0, 403, 1, 3251, 3272, 3293, 306, 1, 270, 19 },
    { 23, 4, 255, 0, 404, 2, 3252, 3273, 3294, 283, 3, 283, 3 },
    { 30, 18, 171, 0, 405, 3, 3253, 3274, 3295, 306, 0, 306, 0 },
    { 23, 20, 96, 0, 407, 4, 3254, 3275, 3296, 323, 0, 323, 0 },
    { 43, 4, 63, 0, 420, 5, 3255, 3276, 3297, 454, 2, 462, 2 },
    { 36, 19, 171, 0, 422, 6, 3256, 3277, 3298, 485, 1, 485, 1 },
    { 39, 11, 60, 0, 406, 7, 3257, 3278, 3299, 314, 4, 318, 0 },
    { 49, 13, 42, 0, 410, 8, 3258, 3279, 3300, 347, 0, 347, 0 },
    { 25, 11, 157, 0, 409, 9, 3259, 3280, 3301, 339, 0, 339, 0 },
    { 21, 15, 136, 0, 408, 10, 3260, 3281, 3302, 331, 0, 333, 0 },
    { 16, 19, 21, 0, 413, 11, 3261, 3282, 3303, 377, 0, 377, 0 },
    { 44, 16, 221, 0, 412, 12, 3262, 3283, 3304, 367, 0, 367, 0 },
    { 42, 20, 194, 0, 411, 13, 3263, 3284, 3305, 358, 0, 358, 0 },
    { 50, 19, 38, 0, 414, 14, 3264, 3285, 3306, 388, 0, 388, 0 },
    { 59, 13, 253, 0, 418, 15, 3265, 3286, 3307, 418, 0, 418, 0 },
    { 9, 5, 21, 0, 417, 16, 3266, 3287, 3308, 431, 2, 431, 2 },
    { 6, 19, 109, 0, 415, 17, 3267, 3288, 3309, 399, 0, 403, 0 },
    { 10, 16, 64, 0, 416, 18, 3268, 3289, 3310, 411, 0, 411, 0 },
    { 57, 20, 6, 0, 419, 19, 3269, 3290, 3311, 441, 0, 441, 0 },
    { 57, 5, 255, 0, 421, 20, 3270, 3291, 3312, 468, 4, 468, 4 }
};

/* 0x0212CDCC the place that was chosen, -1 = none */
static s32 sChosenDestination = -1;

/* the sprites of DestInfo: 0 and 1 the frame, 2 "new", 3 to 10 the icons of the families. aligned(4) because DestInfo_Open enters its loop
 * with a jump to the test and works out 0 + 64 (tile) at run time */
static SpriteEntry sDestInfoSprites[INFO_SPRITE_FAMILIES + FAMILY_ICONS] __attribute__((aligned(4))) = {
    { 444, 0, 0, 2, 0, 1, 0, 0, -1, 0 },
    { 445, 128, 96, 3, 0, 0, 0, 0, -1, 0 },
    { 400, 184, 104, 0, 0, 3, 0, 0, -1, 0 },
    { 147, 34, 106, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 54, 106, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 74, 106, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 94, 106, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 50, 122, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 70, 122, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 90, 122, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 110, 122, 1, 0, 2, 0, 8, -1, 0 }
};

/* 0x021F7C20 id of the task, 0 = none */
static s32 sDestMapTask;

/* ---- functions ---- */

/* 0x020C9FC0 opens the map on which the player chooses a destination. goal: a place that gets a mark, or -1 */
void DestMap_Start(s32 goal)
{
    DestMapTask *task = Task_Create(DestMap_Init, 1024);

    sDestMapTask = Task_GetId(task);
    sChosenDestination = -1;
    task->goal = goal;
}

/* 0x020CA004 the place that was chosen, -1 = the map is still open */
s32 DestMap_GetChoice(void)
{
    if (sDestMapTask != 0) {
        return -1;
    }
    return sChosenDestination;
}

/* 0x020CA028 first run of the task */
void DestMap_Init(void)
{
    DestMapTask *task = Task_GetCurrent();

    DestMap_SetUpScreens();
    task->end = DestMap_End;
    task->update = DestMap_Task;
}

/* 0x020CA054 makes the sub screen the upper one */
void DestMap_SetUpScreens(void)
{
    Task_GetCurrent();
    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(11);
    reg_GX_POWCNT &= ~POWCNT_MAIN_ON_TOP;       /* the sub screen is the upper one */
    Background_SetPrioritiesMain(3, 2, 1, 0);
    Window_SetLayersMain(2, 1);
    Video_ResetTilesMain(0, 1, 1, 1, 1);
    Window_SetLayersSub(0, 1);
    Video_ResetTilesSub(1, 0, 1, 1, 1);
    Background_ResetScroll();
    Font_LoadSub(2, -1, 14);
    Font_LoadSub(0, -1, 15);
    Font_LoadMain(2, -1, 15);
}

/* 0x020CA114 */
void DestMap_End(void)
{
    Task_GetCurrent();
    Background_ResetScroll();
    Font_ReleaseSub(2);
    Font_ReleaseSub(0);
    Font_ReleaseMain(2);
    Screen_ClearSub();
    Screen_ClearMain();
    sDestMapTask = 0;
}

/* 0x020CA154 one frame. The text and the place are variables of their own: one variable for them and the result gives other registers
 * than the ROM's */
void DestMap_Task(void)
{
    DestMapTask *task;
    s32 result;
    s32 text;
    s32 place;

    task = Task_GetCurrent();
    switch (task->step) {
    case DEST_OPEN:
        Backdrop_Start(6, 0, 0);
        DestInfo_Open(&task->info);
        DestView_Open(&task->view, task->goal);
        Sound_PlayMusic(35);
        Screen_FadeIn(SCREEN_MAIN, 0, 1);
        Screen_FadeIn(SCREEN_SUB, 0, 1);
        task->step = DEST_FADE_IN;
        break;
    case DEST_FADE_IN:
        DestView_Update(&task->view);
        if (Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        if (Screen_IsFading(SCREEN_SUB) != 1) {
            task->step = DEST_CHOOSE;
        }
        break;
    case DEST_CHOOSE:
        result = DestView_Update(&task->view);
        task->info.place = task->view.hover;
        DestInfo_Update(&task->info);
        if (result == 1) {
            task->step = DEST_ASK;
        }
        break;
    case DEST_ASK:
        text = DEST_TEXT_MOVE;
        switch (task->view.hover) {
        case PLACE_SUNSHINE_CITY:
            text = DEST_TEXT_RETURN;
            break;
        case PLACE_DARKMOON_CITY:
            text = DEST_TEXT_RETURN;
            break;
        }
        TextInsert_ClearAll();
        if (task->view.hover >= 0 && task->view.hover < PLACES) {
            TextInsert_SetText(0, Place_GetName(task->view.hover));
        }
        Dialog_Open(Text_Get(&sDestMapTexts, text), 1, 13, 3, DIALOG_MAIN);
        task->step = DEST_ANSWER;
        break;
    case DEST_ANSWER:
        if (Dialog_IsWindowMoving() != 0) {
            return;
        }
        result = Dialog_GetAnswer();
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            result = ANSWER_NO;
        }
        if (result == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (result == ANSWER_YES) {
            task->step = DEST_FADE_OUT;
        } else {
            task->step = DEST_CHOOSE;
        }
        break;
    case DEST_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 1);
        Screen_FadeOut(SCREEN_SUB, 0, 1);
        task->step = DEST_WAIT_FADE;
        break;
    case DEST_WAIT_FADE:
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        Sound_StopMusic();
        Backdrop_Stop();
        task->step = DEST_CLOSE;
        break;
    case DEST_CLOSE:
        if (Sound_GetMusic() != -1 || Backdrop_IsOver() != 1) {
            return;
        }
        place = task->view.hover;
        DestInfo_Close(&task->info);
        DestView_Close(&task->view);
        Flag_Set(sDestinations[place].flagVisited);
        sChosenDestination = place;
        Task_EndById(sDestMapTask);
        break;
    }
}

/* 0x020CA41C opens the windows and sprites of the sub screen */
void DestInfo_Open(DestInfo *info)
{
    WindowDesc frame;
    WindowDesc name;
    s32 i;
    s32 tile;
    u16 *text;

    for (i = 0; i < INFO_WINDOWS; i++) {
        info->windows[i].id = NO_WINDOW;
        info->windows[i].graphic = -1;
    }
    info->sprites = -1;
    tile = 0;
    info->windows[0].graphic = WindowGraphic_LoadSub(268, -1, 1);
    frame.flags = WINDOW_SUB;
    frame.x = 0;
    frame.y = 0;
    frame.graphic = info->windows[0].graphic;
    frame.graphicX = 0;
    frame.graphicY = 0;
    frame.width = SCREEN_TILES_X;
    frame.height = SCREEN_TILES_Y;
    frame.textFill = 0;
    frame.frameFill = 0;
    frame.textTiles = 82;
    frame.frameTiles = NO_TILES;
    frame.objTiles = NO_TILES;
    frame.callback = 0;
    info->windows[0].id = Window_Open(&frame);
    text = Text_Get(&sDestMapTexts, DEST_TEXT_CHOOSE);
    Window_DrawText(info->windows[0].id, 0, 18, SCREEN_TILES_X, 2, text, tile, FONT_00, DRAW_WHITE | DRAW_CENTERED);
    tile += SCREEN_TILES_X * 2;
    text = Text_Get(&sDestMapTexts, DEST_TEXT_SPECIES);
    Window_DrawText(info->windows[0].id, 7, 9, 9, 2, text, tile, FONT_00, DRAW_WHITE | DRAW_CENTERED);
    info->sprites = SpriteGroup_Create(sDestInfoSprites, INFO_SPRITE_FAMILIES + FAMILY_ICONS, 0, GROUP_SCREEN_SUB);
    SpriteGroup_Hide(info->sprites, INFO_SPRITE_NEW);
    info->windows[1].graphic = -1;
    name.flags = WINDOW_SUB | WINDOW_NO_FRAME;
    name.x = 1;
    name.y = 6;
    name.graphic = 0;
    name.graphicX = 1;
    name.graphicY = 6;
    name.width = 14;
    name.height = 2;
    name.textFill = 0;
    name.frameFill = 0;
    name.textTiles = 28;
    name.frameTiles = NO_TILES;
    name.objTiles = NO_TILES;
    name.callback = 0;
    info->windows[1].id = Window_Open(&name);
    info->picture = -1;
    info->isNew = 0;
    info->place = -1;
    info->shown = -2;
}

/* 0x020CA5F8 shows info->place when it is another one than before. An error of the original: with no place it reads the flags and, for the
 * picture before, the row in front of the table */
void DestInfo_Update(DestInfo *info)
{
    s32 i;
    s16 number;
    s32 image;
    s32 sprite;
    u16 *text;
    const MapPlace *place;
    const MapPlace *named;

    if (Screen_IsFading(SCREEN_SUB) == 1 || info->shown == info->place) {
        return;
    }
    if (info->place < 0 || info->place >= PLACES) {
        info->place = -1;
    }
    number = info->place;
    place = &sDestinations[number];
    if (Flag_Test(place->flagVisited) != 0) {
        info->isNew = 0;
    } else {
        info->isNew = 1;
    }
    if (info->place >= 0 && info->place < PLACES) {
        place = &sDestinations[info->place];
        info->families = place->families;
    }
    if (info->place == -1) {
        SpriteGroup_Hide(info->sprites, INFO_SPRITE_NEW);
        for (i = 0; i < FAMILY_ICONS; i++) {
            SpriteGroup_SetAnim(info->sprites, i + INFO_SPRITE_FAMILIES, Family_GetIconAnim(-1), ANIM_FOREVER);
        }
        Window_FillText(info->windows[1].id, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        Window_Redraw(info->windows[1].id);
        if (info->picture >= 0) {
            Sprite_DeleteSub(info->picture);
            info->picture = -1;
        }
    } else {
        if (info->isNew == 0) {
            SpriteGroup_Hide(info->sprites, INFO_SPRITE_NEW);
        } else {
            SpriteGroup_Show(info->sprites, INFO_SPRITE_NEW);
        }
        for (i = 0; i < FAMILY_ICONS; i++) {
            if (info->families & (1 << i)) {
                SpriteGroup_SetAnim(info->sprites, i + INFO_SPRITE_FAMILIES, Family_GetIconAnim(i), ANIM_FOREVER);
            } else {
                SpriteGroup_SetAnim(info->sprites, i + INFO_SPRITE_FAMILIES, Family_GetIconAnim(-1), ANIM_FOREVER);
            }
        }
        number = info->place;
        named = &sDestinations[number];
        text = Text_Get(&gPlaceNames, named->name);
        Window_DrawText(info->windows[1].id, 0, 0, 14, 2, text, 0, FONT_B00, DRAW_WHITE | DRAW_CENTERED);
        image = sDestinations[info->place].picture;
        if (image != sDestinations[info->shown].picture) {
            if (info->picture >= 0) {
                Sprite_DeleteSub(info->picture);
                info->picture = -1;
            }
            if (image >= 0) {
                sprite = Sprite_CreateSub(image, 136, 56, 0, 0);
                info->picture = sprite;
                Sprite_SetAnimSub(sprite, 0, ANIM_FOREVER);
                Sprite_SetPrioritySub(info->picture, 0);
                Sprite_SetOrderSub(info->picture, 4);
            }
        }
    }
    info->shown = info->place;
}

/* 0x020CA88C */
void DestInfo_Close(DestInfo *info)
{
    s32 i;

    if (info->picture >= 0) {
        Sprite_DeleteSub(info->picture);
        info->picture = -1;
    }
    if (info->sprites >= 0) {
        SpriteGroup_Delete(info->sprites);
        info->sprites = -1;
    }
    for (i = 0; i < INFO_WINDOWS; i++) {
        if (info->windows[i].id != NO_WINDOW) {
            Window_Close(info->windows[i].id);
            info->windows[i].id = NO_WINDOW;
        }
        if (info->windows[i].graphic >= 0) {
            Graphic_Release(info->windows[i].graphic);
            info->windows[i].graphic = -1;
        }
    }
}

/* 0x020CA918 makes the sprites of the map and works out how far it can scroll; the cursor starts at home */
void DestView_Open(DestView *view, s32 goal)
{
    s32 i;
    s32 minX;
    s32 maxX;
    s32 left;
    s32 right;
    s32 placeX;

    for (i = 0; i < PLACES; i++) {
        view->placeSprites[i] = -1;
    }
    view->scroll = 0;
    view->cursorSprite = -1;
    view->cursor.x = 0;
    view->cursor.y = 0;
    view->hover = -1;
    view->snapped = -1;
    view->moveTo = -1;
    view->silent = 1;
    for (i = 0; i < 2; i++) {
        view->arrowSprites[i] = -1;
    }
    view->goalSprite = -1;
    view->goal = -1;
    for (i = 0; i < 2; i++) {
        view->markSprites[i] = -1;
    }
    view->centerSprite = -1;

    /* the ROM asks for the version both times and stores the same values */
    if (Game_GetVersion()) {
        view->scroll = -128;
    } else {
        view->scroll = -128;
    }
    if (Game_GetVersion()) {
        view->scrollMin = -128;
        view->scrollMax = -128;
    } else {
        view->scrollMin = -128;
        view->scrollMax = -128;
    }

    minX = 99999;
    maxX = -minX;
    for (i = 0; i < PLACES; i++) {
        s16 x = view->scroll + (sDestinations[i].x * 8);
        s16 y = sDestinations[i].y * 8;

        view->placeSprites[i] = Sprite_CreateMain(441, x, y, 1, 0);
        Sprite_SetAnimMain(view->placeSprites[i], 0, ANIM_FOREVER);
        Sprite_SetPriorityMain(view->placeSprites[i], 3);
        Sprite_SetOrderMain(view->placeSprites[i], 3);
        view->open[i] = Flag_Test(sDestinations[i].flagOpen) != 0;
        if (view->open[i] == 0) {
            Sprite_SetFlagsMain(view->placeSprites[i], SPRITE_INVISIBLE);
        } else {
            placeX = sDestinations[i].x * 8;
            Sprite_ClearFlagsMain(view->placeSprites[i], SPRITE_INVISIBLE);
            if (minX > placeX) {
                minX = placeX;
            }
            if (placeX > maxX) {
                maxX = placeX;
            }
        }
    }

    left = 128;
    right = 384;
    minX -= SCROLL_EDGE;
    maxX += SCROLL_EDGE;
    if (minX < left) {
        left = minX;
    }
    if (maxX > right) {
        right = maxX;
    }
    right -= SCREEN_WIDTH;
    if (right < left) {
        right = left;
    }
    view->scrollMin = right * -1;
    view->scrollMax = left * -1;
    if (view->scrollMin >= 0) {
        view->scrollMin = 0;
    } else if (view->scrollMin <= -256) {
        view->scrollMin = -256;
    }
    if (view->scrollMax >= 0) {
        view->scrollMax = 0;
    } else if (view->scrollMax <= -256) {
        view->scrollMax = -256;
    }

    Background_SetScrollMain(0, view->scroll * -1, 0);

    if (Game_GetVersion() != 0) {
        view->cursor.x = sDestinations[PLACE_DARKMOON_CITY].x * 8;
        view->cursor.y = sDestinations[PLACE_DARKMOON_CITY].y * 8;
    } else {
        view->cursor.x = sDestinations[PLACE_SUNSHINE_CITY].x * 8;
        view->cursor.y = sDestinations[PLACE_SUNSHINE_CITY].y * 8;
    }

    view->cursorSprite = Sprite_CreateMain(443, view->cursor.x + view->scroll, view->cursor.y, 0, 0);
    Sprite_SetAnimMain(view->cursorSprite, 0, ANIM_FOREVER);
    Sprite_SetPriorityMain(view->cursorSprite, 3);
    Sprite_SetOrderMain(view->cursorSprite, 0);
    view->hover = DestView_FindPlaceAt(view, view->cursor.x + view->scroll, view->cursor.y);

    view->arrowSprites[0] = Sprite_CreateMain(440, 16, 16, 1, 0);
    Sprite_SetAnimMain(view->arrowSprites[0], 1, ANIM_FOREVER);
    Sprite_SetPriorityMain(view->arrowSprites[0], 3);
    Sprite_SetOrderMain(view->arrowSprites[0], 1);
    Sprite_SetFlagsMain(view->arrowSprites[0], SPRITE_INVISIBLE);

    view->arrowSprites[1] = Sprite_CreateMain(440, 240, 16, 1, 0);
    Sprite_SetAnimMain(view->arrowSprites[1], 3, ANIM_FOREVER);
    Sprite_SetPriorityMain(view->arrowSprites[1], 3);
    Sprite_SetOrderMain(view->arrowSprites[1], 1);
    Sprite_SetFlagsMain(view->arrowSprites[1], SPRITE_INVISIBLE);

    if (goal >= 0 && goal < PLACES) {
        view->goalSprite = Sprite_CreateMain(236, (s16)(sDestinations[goal].x * 8), (s16)(sDestinations[goal].y * 8), 2, 0);
        Sprite_SetAnimMain(view->goalSprite, 1, ANIM_FOREVER);
        Sprite_SetPriorityMain(view->goalSprite, 3);
        Sprite_SetOrderMain(view->goalSprite, 4);
        view->goal = (s16)goal;
    } else {
        view->goal = -1;
    }

    if (view->open[PLACE_MARKED_1] == 1) {
        view->markSprites[0] = Sprite_CreateMain(442, (s16)(sDestinations[PLACE_MARKED_1].x * 8),
                                                 (s16)(sDestinations[PLACE_MARKED_1].y * 8), 4, 0);
        Sprite_SetAnimMain(view->markSprites[0], 0, ANIM_FOREVER);
        Sprite_SetPriorityMain(view->markSprites[0], 3);
        Sprite_SetOrderMain(view->markSprites[0], 6);
    }
    if (view->open[PLACE_MARKED_2] == 1) {
        view->markSprites[1] = Sprite_CreateMain(442, (s16)(sDestinations[PLACE_MARKED_2].x * 8),
                                                 (s16)(sDestinations[PLACE_MARKED_2].y * 8), 4, 0);
        Sprite_SetAnimMain(view->markSprites[1], 1, ANIM_FOREVER);
        Sprite_SetPriorityMain(view->markSprites[1], 3);
        Sprite_SetOrderMain(view->markSprites[1], 6);
    }

    view->centerSprite = Sprite_CreateMain(447, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 5, 0);
    Sprite_SetAnimMain(view->centerSprite, 0, ANIM_FOREVER);
    Sprite_SetPriorityMain(view->centerSprite, 3);
    Sprite_SetOrderMain(view->centerSprite, 5);
    Sprite_SetTranslucentMain(view->centerSprite);

    Blend_SetLevelMain(0, 35);
}

/* 0x020CAEAC one frame: moves the cursor with the pen or the keys, scrolls the map, puts the cursor on a place that is near. Returns 1 when
 * the player chooses the place under the cursor. */
s32 DestView_Update(DestView *view)
{
    s32 flags;
    s32 i;
    s16 home;
    s16 x;
    s16 y;
    Pos16 target;
    Pos16 onScreen;
    s32 chosen;

    flags = 0;
    chosen = 0;
    onScreen.x = view->cursor.x + view->scroll;
    onScreen.y = view->cursor.y;

    if (view->moveTo >= 0) {
        target.x = view->scroll + (sDestinations[view->moveTo].x * 8);
        target.y = sDestinations[view->moveTo].y * 8;
        flags |= VIEW_MOVES | VIEW_SCROLLS;
    } else if (Screen_IsFading(SCREEN_MAIN) != 1) {
        if (Touch_IsHeld()) {
            target.x = Touch_GetX();
            target.y = Touch_GetY();
            flags |= VIEW_MOVES;
            if (Touch_IsPressed() == 0) {
                flags |= VIEW_SCROLLS;
            } else {
                s32 hit = DestView_FindPlaceAt(view, target.x, target.y);

                if (hit == view->hover) {
                    flags |= VIEW_CHOOSES;
                }
            }
        } else {
            target.x = onScreen.x;
            target.y = onScreen.y;
            if (Input_IsHeld(INPUT_DIRECTIONS)) {
                flags |= VIEW_MOVES;
                if (Keys_Held() & KEY_UP) {
                    target.y -= 4;
                }
                if (Keys_Held() & KEY_DOWN) {
                    target.y += 4;
                }
                if (Keys_Held() & KEY_LEFT) {
                    target.x -= 4;
                    if (target.x < SCREEN_WIDTH - SCROLL_EDGE) {
                        flags |= VIEW_SCROLLS;
                    }
                }
                if (Keys_Held() & KEY_RIGHT) {
                    target.x += 4;
                    if (target.x > SCROLL_EDGE) {
                        flags |= VIEW_SCROLLS;
                    }
                }
            } else if (Keys_Pressed() & KEY_A) {
                flags |= VIEW_CHOOSES;
            } else if (Keys_Pressed() & KEY_B) {
                home = Game_GetVersion() ? PLACE_DARKMOON_CITY : PLACE_SUNSHINE_CITY;
                if (view->hover != home) {
                    view->moveTo = home;
                    return 0;
                }
            }
        }
        if (target.x >= SCREEN_WIDTH - 8) {
            target.x = SCREEN_WIDTH - 8;
        } else if (target.x <= 8) {
            target.x = 8;
        }
        if (target.y >= SCREEN_HEIGHT - 8) {
            target.y = SCREEN_HEIGHT - 8;
        } else if (target.y <= 8) {
            target.y = 8;
        }
    }

    if ((flags & VIEW_CHOOSES) && view->hover != -1 && view->moveTo == -1) {
        Sound_PlayEffect(SOUND_CONFIRM);
        view->snapped = -1;
        chosen = 1;
        view->silent = 1;
    }

    if (flags & VIEW_MOVES) {
        Pos16 mid;
        Pos16 from;
        Pos16 to;

        from.x = view->cursor.x;
        from.y = view->cursor.y;
        to.x = target.x - view->scroll;
        to.y = target.y;
        mid.x = (from.x + to.x) / 2;
        mid.y = (from.y + to.y) / 2;
        if (view->snapped == -1 || view->moveTo != -1) {
            Sprite_SetPosMain(view->cursorSprite, (u16)(mid.x + view->scroll), (u16)mid.y);
        }
        view->cursor.x = mid.x;
        view->cursor.y = mid.y;
    }

    if (flags & VIEW_SCROLLS) {
        if (onScreen.x <= SCROLL_EDGE) {
            view->scroll += 2;
            if (view->moveTo >= 0) {
                view->scroll += 2;
            }
        }
        if (onScreen.x >= SCREEN_WIDTH - SCROLL_EDGE) {
            view->scroll -= 2;
            if (view->moveTo >= 0) {
                view->scroll -= 2;
            }
        }
    }

    if (view->scroll >= view->scrollMax) {
        view->scroll = view->scrollMax;
    } else if (view->scroll <= view->scrollMin) {
        view->scroll = view->scrollMin;
    }

    view->hover = DestView_FindPlaceAt(view, view->cursor.x + view->scroll, view->cursor.y);

    if (view->moveTo >= 0 && view->cursor.x > -view->scroll + SCROLL_EDGE
        && view->cursor.x < -view->scroll + (SCREEN_WIDTH - SCROLL_EDGE) && view->moveTo == view->hover) {
        view->moveTo = -1;
        view->snapped = -1;
    }

    if (view->hover != -1) {
        if (view->open[view->hover] == 1 && view->snapped != view->hover) {
            view->cursor.x = sDestinations[view->hover].x * 8;
            view->cursor.y = sDestinations[view->hover].y * 8;
            Sprite_SetPosMain(view->cursorSprite, (u16)(view->cursor.x + view->scroll), (u16)view->cursor.y);
            view->snapped = view->hover;
            if (view->moveTo == -1 && view->silent == 0) {
                Sound_PlayEffect(SOUND_CURSOR);
            }
            view->silent = 0;
        }
    } else {
        view->snapped = -1;
    }

    if (view->hover == -1) {
        Sprite_ChangeAnimMain(view->cursorSprite, 0, 0);
        Sprite_SetOrderMain(view->cursorSprite, 0);
    } else {
        Sprite_ChangeAnimMain(view->cursorSprite, 1, 0);
        Sprite_SetOrderMain(view->cursorSprite, 2);
    }

    for (i = 0; i < PLACES; i++) {
        if (view->open[i]) {
            if (view->hover == i) {
                Sprite_SetFlagsMain(view->placeSprites[i], SPRITE_INVISIBLE);
            } else {
                Sprite_ClearFlagsMain(view->placeSprites[i], SPRITE_INVISIBLE);
            }
        }
    }

    if (view->scroll >= view->scrollMax) {
        Sprite_SetFlagsMain(view->arrowSprites[0], SPRITE_INVISIBLE);
    } else {
        Sprite_ClearFlagsMain(view->arrowSprites[0], SPRITE_INVISIBLE);
    }
    if (view->scroll <= view->scrollMin) {
        Sprite_SetFlagsMain(view->arrowSprites[1], SPRITE_INVISIBLE);
    } else {
        Sprite_ClearFlagsMain(view->arrowSprites[1], SPRITE_INVISIBLE);
    }

    for (i = 0; i < PLACES; i++) {
        x = view->scroll + (sDestinations[i].x * 8);
        y = sDestinations[i].y * 8;
        Sprite_SetPosMain(view->placeSprites[i], x, y);
        if (i == PLACE_MARKED_1 && view->markSprites[0] >= 0) {
            Sprite_SetPosMain(view->markSprites[0], x, y);
        }
        if (i == PLACE_MARKED_2 && view->markSprites[1] >= 0) {
            Sprite_SetPosMain(view->markSprites[1], x, y);
        }
    }

    if (view->goal >= 0) {
        Sprite_SetPosMain(view->goalSprite, (s16)(view->scroll + (sDestinations[view->goal].x * 8)),
                     (s16)(sDestinations[view->goal].y * 8));
    }
    Background_SetScrollMain(0, view->scroll * -1, 0);
    return chosen;
}

/* 0x020CB4FC */
void DestView_Close(DestView *view)
{
    s32 i;

    for (i = 0; i < PLACES; i++) {
        if (view->placeSprites[i] >= 0) {
            Sprite_DeleteMain(view->placeSprites[i]);
            view->placeSprites[i] = -1;
        }
    }
    if (view->cursorSprite >= 0) {
        Sprite_DeleteMain(view->cursorSprite);
        view->cursorSprite = -1;
    }
    for (i = 0; i < 2; i++) {
        if (view->arrowSprites[i] >= 0) {
            Sprite_DeleteMain(view->arrowSprites[i]);
            view->arrowSprites[i] = -1;
        }
    }
    if (view->goalSprite >= 0) {
        Sprite_DeleteMain(view->goalSprite);
        view->goalSprite = -1;
    }
    for (i = 0; i < 2; i++) {
        if (view->markSprites[i] >= 0) {
            Sprite_DeleteMain(view->markSprites[i]);
            view->markSprites[i] = -1;
        }
    }
    if (view->centerSprite >= 0) {
        Sprite_DeleteMain(view->centerSprite);
        view->centerSprite = -1;
    }
}

/* 0x020CB5E0 starts an animation, endless; if the sprite plays it already only with always = 1. Returns 1 if it was started */
s32 Sprite_ChangeAnimMain(s32 sprite, s32 anim, s32 always)
{
    if (always != 0 || anim != Sprite_GetAnimMain(sprite)) {
        Sprite_SetAnimMain((s16)sprite, (s16)anim, ANIM_FOREVER);
        return 1;
    }
    return 0;
}

/* 0x020CB628 the open place less than 10 pixels from a point of the screen, or -1 */
s16 DestView_FindPlaceAt(DestView *view, s16 x, s16 y)
{
    Pos16 place;
    s32 i;

    for (i = 0; i < PLACES; i++) {
        if (view->open[i] == 0) {
            continue;
        }
        place.y = sDestinations[i].y * 8;
        place.x = view->scroll + sDestinations[i].x * 8;
        if ((place.x - x) * (place.x - x) + (place.y - y) * (place.y - y) < 100) {
            return i;
        }
    }
    return -1;
}

/* 0x020CB6BC where the player arrives; an address may be 0 */
void Destination_GetMaps(s32 place, s16 *map, s16 *area, s16 *otherMap, s16 *otherArea)
{
    if (map != 0) {
        *map = sDestinations[place].map;
    }
    if (area != 0) {
        *area = sDestinations[place].area;
    }
    if (otherMap != 0) {
        *otherMap = sDestinations[place].otherMap;
    }
    if (otherArea != 0) {
        *otherArea = sDestinations[place].otherArea;
    }
}

/* 0x020CB73C the sprite that shows the place */
s16 Destination_GetPicture(s32 place)
{
    return sDestinations[place].picture;
}
