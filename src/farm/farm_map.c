/* ov06 0x0228C790-0x0228E748, 37 functions. Variables at 0x02298AE8-0x02298B38.
 * FarmMap_: a farm as a map: the terrain with the goods and the members that walk about on it, on one of the two screens. The player
 * moves a cursor over it (menus of the farm), or the view goes from member to member by itself (tour).
 *
 * FarmView_ and the menus of the farm use it, ov14 shows the partner's farm with it. "place" is the place of a member or of goods in
 * the farm, 0 to 7. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/sprites.h"

/* ---- constants ---- */

/* FarmMapTask.mode */
enum {
    MAP_STILL = 0,
    MAP_CURSOR = 1,
    MAP_TOUR = 2
};

enum {
    TASK_PRIORITY = 0x110,

    HALF_WIDTH = SCREEN_WIDTH / 2,
    HALF_HEIGHT = SCREEN_HEIGHT / 2,

    IMAGE_CURSOR = 0xea,
    IMAGE_MARKER = 0xeb,
    IMAGE_MEMBER_SIGN = 0xec,           /* animation 0 for a guest, 1 for the client of the running quest */

    NO_MEMBER = -1,
    NO_CHARACTER = -1,
    CURSOR_NOT_SHOWN = -2,              /* FarmMap_GetCursorPos */
    MARKER_OUTSIDE = 9999,
    TOUR_STOPS = 16
};

/* ---- types ---- */

/* The goods on the map */
typedef struct {
    void *goods;                        /* list of SaveItem, 0 = no goods are shown */
    s32 *ids;                           /* 0x04: SaveFarm.goods */
    struct {
        s32 characterA;
        s32 characterB;
    } places[FARM_GOODS_PLACES];        /* 0x08: goods have one or two pictures */
    s32 count;                          /* 0x48 */
} FarmMapGoods;

/* The task */
typedef struct {
    void *update;
    u8 pad4[0xc];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 terrain;                        /* 0x1c */
    s32 palette;                        /* 0x20: of the cursor; the marker takes the next one */
    u32 flags;                          /* 0x24: FARM_MAP_SUB */
    s32 map;                            /* 0x28: number of the map */
    s16 maxScrollX;                     /* 0x2c */
    s16 maxScrollY;
    u8 mode;                            /* 0x30: MAP_... */
    u8 gliding;                         /* 0x31: 1 = cursor and map are on their way to the target, no input */
    u8 pad32[2];
    s16 cursorX;                        /* 0x34: place of the cursor on the map */
    s16 cursorY;
    s16 targetX;                        /* 0x38: where it shall go */
    s16 targetY;
    s16 scrollX;                        /* 0x3c: place of the screen on the map */
    s16 scrollY;
    s32 cursorSprite;                   /* 0x40 */
    s32 unused44;                       /* 0x44: only set to -1 */
    DigimonData *digimon;               /* 0x48: the list that the ids belong to, 0 = no members are shown */
    s32 *memberIds;                     /* 0x4c: SaveFarm.members */
    s32 memberCharacters[FARM_MEMBER_PLACES]; /* 0x50 */
    s32 memberCount;                    /* 0x70 */
    s32 selected;                       /* 0x74: place of the member under the cursor, NO_MEMBER */
    s32 guestSign;                      /* 0x78: sprites */
    s32 clientSign;                     /* 0x7c */
    FarmMapGoods *goods;                /* 0x80 */
    s32 marker;                         /* 0x84: sprite below the chosen member */
    s32 tourWait;                       /* 0x88: frames until the next stop */
    s32 tourCharacters[TOUR_STOPS];     /* 0x8c */
    s32 tourNext;                       /* 0xcc */
    s32 tourCount;                      /* 0xd0 */
    s32 heldCharacter;                  /* 0xd4: the member that stands still, because somebody talks to it, NO_CHARACTER */
} FarmMapTask;

/* A sprite or a MapCharacter: the whole pixels of its place */
typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
} PixelPlace;

/* A MapCharacter, only the part that this file uses */
typedef struct {
    u8 pad0[0x78];
    s16 animTime;
    s16 pose;
} CharacterPose;

typedef struct {
    s16 x;
    s16 y;
} Point;

/* ---- functions of this file (the others stand in the shared headers) ---- */

DigimonData *FarmMap_FindMember(FarmMapTask *task, s32 place);
void FarmMap_Init(FarmMapTask *task);
void FarmMap_End(void);
void FarmMap_UpdateCursor(FarmMapTask *task);
void FarmMap_GlideCursor(FarmMapTask *task);
void FarmMap_NextTourStop(FarmMapTask *task);
void FarmMap_LoadMap(FarmMapTask *task);
void FarmMap_ScrollMap(FarmMapTask *task);
void FarmMap_UnloadMap(FarmMapTask *task);
void FarmMap_CreateMarker(FarmMapTask *task);
void FarmMap_UpdateMarker(FarmMapTask *task);
void FarmMap_DeleteMarker(FarmMapTask *task);
void FarmMap_CreateMembers(FarmMapTask *task, s32 shuffled);
void FarmMap_UpdateMembers(FarmMapTask *task);
void FarmMap_DeleteMembers(FarmMapTask *task);
void FarmMap_CreateGoods(FarmMapTask *task);
void FarmMap_DeleteGoods(FarmMapTask *task);

/* ---- variables ---- */

/* 0x02298AEC the task points at it */
FarmMapGoods sFarmMapGoods;

/* 0x02298AE8 the task's id, 0 = no map */
s32 sFarmMapTaskId;

/* ---- functions ---- */

/* 0x0228C790 the record of the member at a place, NULL = none */
DigimonData *FarmMap_FindMember(FarmMapTask *task, s32 place)
{
    s32 i;
    s32 id;
    DigimonData *entry;
    DigimonData *list;

    id = task->memberIds[place];
    if (id == 0) {
        return NULL;
    }
    list = task->digimon;
    if (list == NULL) {
        return NULL;
    }
    entry = list;
    for (i = 0; i < MAX_DIGIMON; i++, entry++) {
        if (id == entry->id) {
            return &list[i];
        }
    }
    return NULL;
}

/* 0x0228C7E8 opens the map of a terrain, still without members and goods. flags: FARM_MAP_SUB or 0; palette: of the cursor */
void FarmMap_Open(s32 terrain, s32 flags, s32 palette)
{
    FarmMapTask *task = Task_Create(FarmMap_Task, TASK_PRIORITY);

    MI_CpuFill8(&sFarmMapGoods, 0, sizeof(sFarmMapGoods));
    task->goods = &sFarmMapGoods;
    task->terrain = terrain;
    task->palette = palette;
    task->flags = flags;
    FarmMap_Init(task);
    sFarmMapTaskId = Task_GetId(task);
    task->cursorSprite = -1;
    task->unused44 = -1;
}

/* 0x0228C860 closes the map; members and goods should be hidden before */
void FarmMap_Close(void)
{
    if (sFarmMapTaskId == 0) {
        return;
    }
    FarmMap_HideCursor();
    Task_EndById(sFarmMapTaskId);
}

/* 0x0228C88C 1 when the map is gone */
s32 FarmMap_IsClosed(void)
{
    return sFarmMapTaskId == 0;
}

/* 0x0228C8A8 shows the cursor and lets the player move it. image: FARM_MAP_USUAL_CURSOR or another one; x, y: place on the map, both
 * negative = the middle of the screen. Ends a tour. 0 = not possible (no map, or it is not on the screen that Screen_IsUpper asks
 * for) */
s32 FarmMap_ShowCursor(s32 image, s32 x, s32 y)
{
    FarmMapTask *task;
    s32 screenX;
    s32 screenY;

    if (sFarmMapTaskId == 0) {
        return 0;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (Screen_IsUpper(task->flags & FARM_MAP_SUB) == 0) {
        return 0;
    }
    if (task->mode == MAP_TOUR) {
        FarmMap_StopTour();
    }
    if (x < 0 && y < 0) {
        task->cursorX = task->scrollX + HALF_WIDTH;
        task->cursorY = task->scrollY + HALF_HEIGHT;
    } else {
        task->cursorX = x;
        task->cursorY = y;
    }
    screenX = (s16)(task->cursorX - task->scrollX);
    screenY = (s16)(task->cursorY - task->scrollY);
    if (task->cursorSprite == -1) {
        task->cursorSprite = Sprite_Create((task->flags & FARM_MAP_SUB) == 0, image < 0 ? IMAGE_CURSOR : image, screenX, screenY,
                                           task->palette, 0);
        Sprite_SetOrder((task->flags & FARM_MAP_SUB) == 0, task->cursorSprite, 0);
    }
    task->mode = MAP_CURSOR;
    task->targetX = task->cursorX;
    task->targetY = task->cursorY;
    task->gliding = 1;
    return 1;
}

/* 0x0228C9F0 gives the place of the cursor, on the screen or else on the map. Answer: -1, or CURSOR_NOT_SHOWN */
s32 FarmMap_GetCursorPos(s32 onScreen, s16 *x, s16 *y)
{
    FarmMapTask *task;
    PixelPlace *sprite;

    if (sFarmMapTaskId == 0) {
        return CURSOR_NOT_SHOWN;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (task->mode != MAP_CURSOR) {
        return CURSOR_NOT_SHOWN;
    }
    sprite = Sprite_Get((task->flags & FARM_MAP_SUB) == 0, task->cursorSprite);
    if (x != 0) {
        *x = sprite->x;
        if (onScreen == 0) {
            *x += task->scrollX;
        }
    }
    if (y != 0) {
        *y = sprite->y;
        if (onScreen == 0) {
            *y += task->scrollY;
        }
    }
    return -1;
}

/* 0x0228CAA0 takes the cursor away. 0 = there was none */
s32 FarmMap_HideCursor(void)
{
    FarmMapTask *task;

    if (sFarmMapTaskId == 0) {
        return 0;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (task->cursorSprite < 0) {
        return 0;
    }
    Sprite_Delete((task->flags & FARM_MAP_SUB) == 0, task->cursorSprite);
    task->cursorSprite = -1;
    task->gliding = 0;
    task->mode = MAP_STILL;
    return 1;
}

/* 0x0228CB04 starts the tour: the view goes from member to member by itself */
s32 FarmMap_StartTour(void)
{
    FarmMapTask *task;
    s32 i;

    if (sFarmMapTaskId == 0) {
        return 0;
    }
    task = Task_GetById(sFarmMapTaskId);
    FarmMap_HideCursor();
    task->tourCount = 0;
    for (i = 0; i < task->memberCount && task->tourCount < TOUR_STOPS; i++) {
        task->tourCharacters[task->tourCount++] = task->memberCharacters[i];
    }
    task->tourNext = 0;
    task->tourWait = 180;
    task->mode = MAP_TOUR;
    return 1;
}

/* 0x0228CB8C ends the tour where it is. 1 = there was one */
s32 FarmMap_StopTour(void)
{
    FarmMapTask *task;
    BOOL wasOnTour = 1;

    if (sFarmMapTaskId == 0) {
        return 0;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (task->mode != MAP_TOUR) {
        wasOnTour = 0;
    }
    if (Map_IsScrollDone((task->flags & FARM_MAP_SUB) == 0) != 0) {
        Map_StopScroll((task->flags & FARM_MAP_SUB) == 0);
    }
    Map_GetScroll((task->flags & FARM_MAP_SUB) == 0, &task->scrollX, &task->scrollY, 0, 0);
    task->mode = MAP_STILL;
    task->gliding = 0;
    return wasOnTour;
}

/* 0x0228CC28 place of the member under the cursor, NO_MEMBER = none; 0 also if there is no map */
s32 FarmMap_GetSelected(void)
{
    FarmMapTask *task;

    if (sFarmMapTaskId == 0) {
        return 0;
    }
    task = Task_GetById(sFarmMapTaskId);
    return task->selected;
}

/* 0x0228CC50 lets a member stand still while the player deals with it, and hides cursor and marker. Answer: its character */
s32 FarmMap_HoldMember(s32 place)
{
    FarmMapTask *task;
    CharacterPose *character;

    if (sFarmMapTaskId == 0) {
        return 0;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (task->cursorSprite >= 0) {
        Sprite_SetFlags((task->flags & FARM_MAP_SUB) == 0, task->cursorSprite, SPRITE_HIDDEN);
    }
    if (task->marker >= 0) {
        Sprite_SetFlags((task->flags & FARM_MAP_SUB) == 0, task->marker, SPRITE_HIDDEN);
    }
    task->heldCharacter = task->memberCharacters[place];
    character = Character_Get((task->flags & FARM_MAP_SUB) == 0, task->heldCharacter);
    character->animTime = 0;
    character->pose = POSE_FRONT;
    return task->heldCharacter;
}

/* 0x0228CCFC lets this member go on and shows cursor and marker again */
void FarmMap_ReleaseMember(void)
{
    FarmMapTask *task;
    CharacterPose *character;

    if (sFarmMapTaskId == 0) {
        return;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (task->heldCharacter == NO_CHARACTER) {
        return;
    }
    if (task->cursorSprite >= 0) {
        Sprite_ClearFlags((task->flags & FARM_MAP_SUB) == 0, task->cursorSprite, SPRITE_HIDDEN);
    }
    if (task->marker >= 0) {
        Sprite_ClearFlags((task->flags & FARM_MAP_SUB) == 0, task->marker, SPRITE_HIDDEN);
    }
    if ((task->flags & FARM_MAP_SUB) != 0) {
        character = Character_GetSub(task->heldCharacter);
    } else {
        character = Character_GetMain(task->heldCharacter);
    }
    character->animTime = 0;
    character->pose = POSE_UP;
    task->heldCharacter = NO_CHARACTER;
}

/* 0x0228CDA8 shows the members. ids: SaveFarm.members, digimon: the list that they belong to, shuffled: FARM_MAP_SHUFFLED = at drawn
 * places */
void FarmMap_ShowMembers(void *ids, void *digimon, s32 shuffled)
{
    FarmMapTask *task;
    u8 mode;

    if (sFarmMapTaskId == 0) {
        return;
    }
    task = Task_GetById(sFarmMapTaskId);
    mode = task->mode;
    if (mode == MAP_TOUR) {
        FarmMap_StopTour();
    }
    if (task->digimon != 0) {
        FarmMap_DeleteMembers(task);
    }
    task->digimon = digimon;
    task->memberIds = ids;
    FarmMap_CreateMembers(task, shuffled);
    if (mode == MAP_TOUR) {
        FarmMap_StartTour();
    }
}

/* 0x0228CE1C takes the members away */
void FarmMap_HideMembers(void)
{
    FarmMapTask *task;
    u8 mode;

    if (sFarmMapTaskId == 0) {
        return;
    }
    task = Task_GetById(sFarmMapTaskId);
    mode = task->mode;
    if (mode == MAP_TOUR) {
        FarmMap_StopTour();
    }
    FarmMap_DeleteMembers(task);
    if (mode == MAP_TOUR) {
        FarmMap_StartTour();
    }
}

/* 0x0228CE64 shows the goods. ids: SaveFarm.goods, goods: the list that they belong to */
void FarmMap_ShowGoods(void *ids, void *goods)
{
    FarmMapTask *task;

    if (sFarmMapTaskId == 0) {
        return;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (task->goods->goods != 0) {
        FarmMap_DeleteGoods(task);
    }
    task->goods->goods = goods;
    task->goods->ids = ids;
    FarmMap_CreateGoods(task);
}

/* 0x0228CEBC takes the goods away */
void FarmMap_HideGoods(void)
{
    if (sFarmMapTaskId != 0) {
        FarmMap_DeleteGoods(Task_GetById(sFarmMapTaskId));
    }
}

/* 0x0228CEE0 place of the cursor on the screen: out[0] x, out[1] y. 0 = there is no cursor */
s32 FarmMap_GetCursorScreenPos(s16 *out)
{
    FarmMapTask *task;
    PixelPlace *sprite;

    if (out == NULL) {
        return 0;
    }
    if (sFarmMapTaskId == 0) {
        return 0;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (task->mode != MAP_CURSOR) {
        return 0;
    }
    sprite = Sprite_Get((task->flags & FARM_MAP_SUB) == 0, task->cursorSprite);
    out[0] = sprite->x;
    out[1] = sprite->y;
    return 1;
}

/* 0x0228CF50 character of the member at a place, -1 = none. The test lets the number of the members itself through, too */
s32 FarmMap_GetMemberCharacter(s32 place)
{
    FarmMapTask *task;

    if (sFarmMapTaskId == 0) {
        return -1;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (place < 0 || place > task->memberCount) {
        return -1;
    }
    return task->memberCharacters[place];
}

/* 0x0228CF9C id of the Digimon at a place, 0 = none; the same test */
s32 FarmMap_GetMemberId(s32 place)
{
    FarmMapTask *task;

    if (sFarmMapTaskId == 0) {
        return 0;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (place < 0 || place > task->memberCount) {
        return 0;
    }
    return task->memberIds[place];
}

/* 0x0228CFE8 moves the view to goods, for an event there. Answer: their two characters. No such place: the view goes to the place that the
 * terrain has for events, answer 0 */
void *FarmMap_LookAtGoods(s32 place)
{
    PixelPlace *character;
    Point point;
    s32 x;
    s32 y;
    void *characters;
    FarmMapTask *task;

    if (sFarmMapTaskId == 0) {
        return 0;
    }
    task = Task_GetById(sFarmMapTaskId);
    if (place < 0 || place >= task->goods->count) {
        Terrain_GetEventPos(task->terrain, &point);
        x = point.x;
        y = point.y;
        characters = 0;
    } else {
        character = Character_Get((task->flags & FARM_MAP_SUB) == 0, task->goods->places[place].characterA);
        x = character->x;
        y = character->y;
        characters = &task->goods->places[place];
    }
    task->cursorX = x;
    task->cursorY = y;
    task->targetX = task->cursorX;
    task->targetY = task->cursorY;
    task->scrollX = task->cursorX - HALF_WIDTH;
    task->scrollY = task->cursorY - HALF_HEIGHT;
    if (task->scrollX > task->maxScrollX) {
        task->scrollX = task->maxScrollX;
    } else if (task->scrollX < 0) {
        task->scrollX = 0;
    }
    if (task->scrollY > task->maxScrollY) {
        task->scrollY = task->maxScrollY;
    } else if (task->scrollY < 0) {
        task->scrollY = 0;
    }
    Map_ScrollTo((task->flags & FARM_MAP_SUB) == 0, task->scrollX, task->scrollY, SCROLL_AT_ONCE);
    return characters;
}

/* 0x0228D10C sets the start values and loads the map */
void FarmMap_Init(FarmMapTask *task)
{
    s32 i;

    task->map = Terrain_GetMap(task->terrain);
    task->mode = MAP_STILL;
    task->gliding = 0;
    task->cursorX = HALF_WIDTH;
    task->cursorY = HALF_HEIGHT;
    task->targetX = task->cursorX;
    task->targetY = task->cursorY;
    task->scrollX = task->cursorX - HALF_WIDTH;
    task->scrollY = task->cursorY - HALF_HEIGHT;
    FarmMap_LoadMap(task);
    task->digimon = 0;
    task->memberIds = 0;
    for (i = 0; i < FARM_MEMBER_PLACES; i++) {
        task->memberCharacters[i] = NO_CHARACTER;
    }
    task->memberCount = 0;
    task->selected = NO_MEMBER;
    FarmMap_CreateMarker(task);
    task->goods->goods = 0;
    task->goods->ids = 0;
    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        task->goods->places[i].characterA = NO_CHARACTER;
        task->goods->places[i].characterB = NO_CHARACTER;
    }
    task->goods->count = 0;
    if (task->scrollX > task->maxScrollX) {
        task->scrollX = task->maxScrollX;
    } else if (task->scrollX < 0) {
        task->scrollX = 0;
    }
    if (task->scrollY > task->maxScrollY) {
        task->scrollY = task->maxScrollY;
    } else if (task->scrollY < 0) {
        task->scrollY = 0;
    }
    task->onEnd = FarmMap_End;
    task->update = FarmMap_Task;
    task->heldCharacter = NO_CHARACTER;
}

/* 0x0228D24C runs when the task ends */
void FarmMap_End(void)
{
    void *task = Task_GetCurrent();

    FarmMap_DeleteMarker(task);
    FarmMap_DeleteMembers(task);
    FarmMap_UnloadMap(task);
    sFarmMapTaskId = 0;
}

/* 0x0228D280 every frame: cursor, map, members, marker. The cursor rests as long as a member is held */
void FarmMap_Task(void)
{
    FarmMapTask *task = Task_GetCurrent();

    if (task->heldCharacter == NO_CHARACTER) {
        if (task->gliding == 0) {
            FarmMap_UpdateCursor(task);
        } else {
            FarmMap_GlideCursor(task);
        }
        if (task->cursorSprite >= 0) {
            PixelPlace *sprite = Sprite_Get((task->flags & FARM_MAP_SUB) == 0, task->cursorSprite);

            sprite->x = task->cursorX - task->scrollX;
            sprite->y = task->cursorY - task->scrollY;
        }
    }
    FarmMap_ScrollMap(task);
    FarmMap_UpdateMembers(task);
    FarmMap_UpdateMarker(task);
}

/* 0x0228D310 moves the cursor with pen or keys, L and R jump to the member before or after; near the edge of the screen the map
 * scrolls. On a tour it counts until the next stop */
void FarmMap_UpdateCursor(FarmMapTask *task)
{
    s32 atSide;                 /* the cursor may be near an edge, the map may scroll */
    s32 atTop;
    s32 step;
    s32 x;                      /* place on the screen */
    s32 y;
    Rect16 box;

    x = (s16)(task->cursorX - task->scrollX);
    y = (s16)(task->cursorY - task->scrollY);
    atSide = 0;
    atTop = 0;
    if (task->mode == MAP_CURSOR) {
        if (Touch_IsHeld() != 0) {
            x = (s16)Touch_GetX();
            y = (s16)Touch_GetY();
            atSide = 1;
            atTop = 1;
        } else if ((Keys_Held() & KEYS_ALL_DIRECTIONS) != 0) {
            if ((Keys_Held() & KEY_UP) != 0) {
                y = (s16)(y - 4);
                if (y < 48) {
                    atTop = 1;
                }
            } else if ((Keys_Held() & KEY_DOWN) != 0) {
                y = (s16)(y + 4);
                if (y > 144) {
                    atTop = 1;
                }
            }
            if ((Keys_Held() & KEY_LEFT) != 0) {
                x = (s16)(x - 4);
                if (x < 64) {
                    atSide = 1;
                }
            } else if ((Keys_Held() & KEY_RIGHT) != 0) {
                x = (s16)(x + 4);
                if (x > 192) {
                    atSide = 1;
                }
            }
        } else if ((Keys_Pressed() & (KEY_L | KEY_R)) != 0 && task->memberCount > 0) {
            step = 0;
            if ((Keys_Pressed() & KEY_L) != 0) {
                step = -1;
            } else if ((Keys_Pressed() & KEY_R) != 0) {
                step = 1;
            }
            if (step != 0) {
                if (task->selected == NO_MEMBER) {
                    task->selected = 0;
                } else {
                    if ((Digimon_GetFlags(FarmMap_FindMember(task, task->selected)) & DIGIMON_MATCHING_EGG) == 0) {
                        Character_ResumeWander(!(task->flags & FARM_MAP_SUB), task->memberCharacters[task->selected]);
                    }
                    task->selected = (task->selected + task->memberCount + step) % task->memberCount;
                }
                box = Character_GetBox(!(task->flags & FARM_MAP_SUB), task->memberCharacters[task->selected]);
                task->targetX = (s16)(task->scrollX + (box.x + box.w / 2));
                task->targetY = (s16)(task->scrollY + (box.y + box.h / 2));
                task->gliding = 1;
                return;
            }
        }
        if (x > 248) {
            x = 248;
        } else if (x < 4) {
            x = 4;
        }
        if (y > 188) {
            y = 188;
        } else if (y < 8) {
            y = 8;
        }
    }
    if (atSide != 0) {
        if (x < 32) {
            task->scrollX -= 4;
        } else if (x < 64) {
            task->scrollX -= 2;
            if (task->scrollX > 0) {
                x = (s16)(x + 2);
            }
        }
        if (x > 224) {
            task->scrollX += 4;
        } else if (x > 192) {
            task->scrollX += 2;
            if (task->scrollX < task->maxScrollX) {
                x = (s16)(x - 2);
            }
        }
    }
    if (atTop != 0) {
        if (y < 24) {
            task->scrollY -= 4;
        } else if (y < 48) {
            task->scrollY -= 2;
            if (task->scrollY > 0) {
                y = (s16)(y + 2);
            }
        }
        if (y > 168) {
            task->scrollY += 4;
        } else if (y > 144) {
            task->scrollY += 2;
            if (task->scrollY < task->maxScrollY) {
                y = (s16)(y - 2);
            }
        }
    }
    if (task->scrollX > task->maxScrollX) {
        task->scrollX = task->maxScrollX;
    } else if (task->scrollX < 0) {
        task->scrollX = 0;
    }
    if (task->scrollY > task->maxScrollY) {
        task->scrollY = task->maxScrollY;
    } else if (task->scrollY < 0) {
        task->scrollY = 0;
    }
    task->targetX = (s16)(x + task->scrollX);
    task->targetY = (s16)(y + task->scrollY);
    task->cursorX = Value_StepHalfway(task->cursorX, task->targetX);
    task->cursorY = Value_StepHalfway(task->cursorY, task->targetY);
    if (task->mode == MAP_TOUR && Map_IsScrollDone(!(task->flags & FARM_MAP_SUB)) == 1) {
        if (task->tourWait > 0) {
            task->tourWait--;
        } else {
            FarmMap_NextTourStop(task);
        }
    }
}

/* 0x0228D740 brings cursor and map to the target, then gives the cursor back to the player */
void FarmMap_GlideCursor(FarmMapTask *task)
{
    s32 moved = 0;
    s32 newScrollX = (s16)(task->targetX - HALF_WIDTH);
    s32 newScrollY;
    s32 distanceX;
    s32 distanceY;

    if (newScrollX < 0) {
        newScrollX = 0;
    }
    if (newScrollX > task->maxScrollX) {
        newScrollX = task->maxScrollX;
    }
    newScrollY = (s16)(task->targetY - HALF_HEIGHT);
    if (newScrollY < 0) {
        newScrollY = 0;
    }
    if (newScrollY > task->maxScrollY) {
        newScrollY = task->maxScrollY;
    }
    distanceX = (s16)(newScrollX - task->scrollX);
    distanceY = (s16)(newScrollY - task->scrollY);
    if (task->scrollX < newScrollX && distanceX > 32) {
        task->scrollX += 8;
        moved = 1;
    } else if (task->scrollX > newScrollX && distanceX < -32) {
        task->scrollX -= 8;
        moved = 1;
    }
    if (task->scrollY < newScrollY && distanceY > 24) {
        task->scrollY += 8;
        moved = 1;
    } else if (task->scrollY > newScrollY && distanceY < -24) {
        task->scrollY -= 8;
        moved = 1;
    }
    task->cursorX = Value_StepHalfway(task->cursorX, task->targetX);
    task->cursorY = Value_StepHalfway(task->cursorY, task->targetY);
    if (moved == 0 && task->cursorX == task->targetX && task->cursorY == task->targetY) {
        task->gliding = 0;
    }
}

/* 0x0228D880 goes to the next stop of the tour: the next member; with one member in turns to it and to a drawn place, without members
 * always to a drawn place. Stays 2 to 5 seconds */
void FarmMap_NextTourStop(FarmMapTask *task)
{
    s32 x;
    s32 y;
    PixelPlace *character;
    s32 slot;

    if (task->tourCount == 0) {
        x = Random_Below((u16)task->maxScrollX);
        y = Random_Below((u16)task->maxScrollY);
    } else if (task->tourCount == 1) {
        if (task->tourNext == 0) {
            character = Character_Get((task->flags & FARM_MAP_SUB) == 0, task->tourCharacters[task->tourNext]);
            x = character->x - HALF_WIDTH;
            y = character->y - HALF_HEIGHT;
            task->tourNext = 1;
        } else {
            x = Random_Below((u16)task->maxScrollX);
            y = Random_Below((u16)task->maxScrollY);
            task->tourNext = 0;
        }
    } else {
        slot = task->tourCharacters[task->tourNext];
        task->tourNext = (task->tourNext + 1) % task->tourCount;
        character = Character_Get((task->flags & FARM_MAP_SUB) == 0, slot);
        x = character->x - HALF_WIDTH;
        y = character->y - HALF_HEIGHT;
    }
    task->scrollX = x;
    task->scrollY = y;
    task->tourWait = Random_Below(180) + 120;
    Map_ScrollTo((task->flags & FARM_MAP_SUB) == 0, task->scrollX, task->scrollY, 1);
}

/* 0x0228D994 loads the map and starts at a drawn place */
void FarmMap_LoadMap(FarmMapTask *task)
{
    u16 width;                  /* of the map, in tiles */
    u16 height;

    if (task->flags & FARM_MAP_SUB) {
        Screen_ClearSub();
        Screen_SetMode(2);
        Background_SetScrollSub(0, 0, 0);
        Background_SetScrollSub(1, 0, 0);
        Background_SetScrollSub(2, 0, 0);
        Background_SetScrollSub(3, 0, 0);
        Map_StartSub();
        Character_StartSub();
        Map_LoadSub(task->map, 0, 0);
        Map_StartColorsSub();
        Map_ScrollToSub(task->scrollX, task->scrollY, SCROLL_AT_ONCE);
        Map_GetScrollSub(0, 0, &width, &height);
    } else {
        Screen_ClearMain();
        Screen_SetMode(1);
        Background_SetScrollMain(0, 0, 0);
        Background_SetScrollMain(1, 0, 0);
        Background_SetScrollMain(2, 0, 0);
        Background_SetScrollMain(3, 0, 0);
        Map_StartMain();
        Character_StartMain();
        Map_LoadMain(task->map, 0, 0);
        Map_StartColorsMain();
        Map_ScrollToMain(task->scrollX, task->scrollY, SCROLL_AT_ONCE);
        Map_GetScrollMain(0, 0, &width, &height);
    }
    task->maxScrollX = width * 8 - SCREEN_WIDTH;
    task->maxScrollY = height * 8 - SCREEN_HEIGHT;
    task->scrollX = Random_Below((u16)task->maxScrollX);
    task->scrollY = Random_Below((u16)task->maxScrollY);
    if (task->scrollX > task->maxScrollX) {
        task->scrollX = task->maxScrollX;
    } else if (task->scrollX < 0) {
        task->scrollX = 0;
    }
    if (task->scrollY > task->maxScrollY) {
        task->scrollY = task->maxScrollY;
    } else if (task->scrollY < 0) {
        task->scrollY = 0;
    }
    Map_ScrollTo((task->flags & FARM_MAP_SUB) == 0, task->scrollX, task->scrollY, SCROLL_AT_ONCE);
}

/* 0x0228DB78 puts the map where it belongs; on a tour it scrolls by itself */
void FarmMap_ScrollMap(FarmMapTask *task)
{
    if (task->mode != MAP_TOUR) {
        Map_ScrollTo((task->flags & FARM_MAP_SUB) == 0, task->scrollX, task->scrollY, SCROLL_AT_ONCE);
    }
}

/* 0x0228DBB0 takes the map away with all sprites and characters of its screen */
void FarmMap_UnloadMap(FarmMapTask *task)
{
    if (task->flags & FARM_MAP_SUB) {
        Map_StopColorsSub();
        Sprite_DeleteAllSub();
        Character_RemoveAllSub();
        Character_StopSub();
        Map_EndTaskSub();
    } else {
        Map_StopColorsMain();
        Sprite_DeleteAllMain();
        Character_RemoveAllMain();
        Character_StopMain();
        Map_EndTaskMain();
    }
}

/* 0x0228DBF0 makes the marker for the chosen member, still outside the screen */
void FarmMap_CreateMarker(FarmMapTask *task)
{
    task->marker = Sprite_Create((task->flags & FARM_MAP_SUB) == 0, IMAGE_MARKER, MARKER_OUTSIDE, MARKER_OUTSIDE,
                                 task->palette + 1, 0);
    Sprite_SetOrder((task->flags & FARM_MAP_SUB) == 0, task->marker, 63);
    Sprite_SetPriority((task->flags & FARM_MAP_SUB) == 0, task->marker, 3);
    Sprite_SetAnim((task->flags & FARM_MAP_SUB) == 0, task->marker, 0, ANIM_FOREVER);
}

/* 0x0228DCA0 puts the marker below the member under the cursor */
void FarmMap_UpdateMarker(FarmMapTask *task)
{
    Rect16 box;
    s32 x = MARKER_OUTSIDE;
    s32 y = MARKER_OUTSIDE;

    if (task->marker < 0) {
        return;
    }
    if (task->memberCount > 0 && task->mode == MAP_CURSOR && task->selected >= 0) {
        box = Character_GetBox((task->flags & FARM_MAP_SUB) == 0, task->memberCharacters[task->selected]);
        x = box.x + box.w / 2;
        y = box.y + box.h;
    }
    if (task->flags & FARM_MAP_SUB) {
        Sprite_SetPosSub(task->marker, (u16)x, (u16)y);
    } else {
        Sprite_SetPosMain(task->marker, (u16)x, (u16)y);
    }
}

/* 0x0228DD6C takes the marker away */
void FarmMap_DeleteMarker(FarmMapTask *task)
{
    if (task->marker < 0) {
        return;
    }
    Sprite_Delete((task->flags & FARM_MAP_SUB) == 0, task->marker);
    task->marker = -1;
}

/* 0x0228DDA0 makes a character for each member; they wander about, but a DigiEgg stays where it is. And two signs, for a guest and
 * for the client of a quest */
void FarmMap_CreateMembers(FarmMapTask *task, s32 shuffled)
{
    u32 order[FARM_MEMBER_PLACES] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    s16 place[2];
    u16 i;
    s32 maxMembers;
    s32 first;
    s32 second;
    u32 swapped;
    u16 round;

    for (i = 0; i < FARM_MEMBER_PLACES; i++) {
        task->memberCharacters[i] = NO_CHARACTER;
    }
    maxMembers = Terrain_GetMaxMembers(task->terrain);
    task->memberCount = 0;
    for (i = 0; i < maxMembers && task->memberIds[i] != 0; i++) {
        task->memberCount++;
    }
    for (i = 0; i < task->memberCount; i++) {
        order[i] = i;
    }
    if (shuffled == FARM_MAP_SHUFFLED) {
        for (round = 0; round < 16; round++) {
            first = Random_Below((u16)(task->memberCount * 10)) / 10;
            second = Random_Below((u16)(task->memberCount * 10)) / 10;
            swapped = order[first];
            order[first] = order[second];
            order[second] = swapped;
        }
    }
    for (i = 0; i < task->memberCount; i++) {
        s32 kind = Digimon_GetCharacterInList(task->digimon, task->memberIds[i]);

        Terrain_GetMemberPos(task->terrain, order[i], place);
        task->memberCharacters[i] = Character_Create((task->flags & FARM_MAP_SUB) == 0, kind, place[0], place[1], i + 2);
        Character_SetFlags((task->flags & FARM_MAP_SUB) == 0, task->memberCharacters[i], CHARACTER_COLLIDES);
        if ((Digimon_GetFlags(FarmMap_FindMember(task, i)) & DIGIMON_MATCHING_EGG) == 0) {
            Character_Wander((task->flags & FARM_MAP_SUB) == 0, task->memberCharacters[i], 64, 48);
        }
    }
    task->selected = NO_MEMBER;
    task->guestSign = Sprite_Create((task->flags & FARM_MAP_SUB) == 0, IMAGE_MEMBER_SIGN, OFF_SCREEN, OFF_SCREEN, 2, 0);
    Sprite_SetAnim((task->flags & FARM_MAP_SUB) == 0, task->guestSign, 0, ANIM_FOREVER);
    Sprite_SetPriority((task->flags & FARM_MAP_SUB) == 0, task->guestSign, 2);
    Sprite_SetOrder((task->flags & FARM_MAP_SUB) == 0, task->guestSign, 3);
    task->clientSign = Sprite_Create((task->flags & FARM_MAP_SUB) == 0, IMAGE_MEMBER_SIGN, OFF_SCREEN, OFF_SCREEN, 2, 0);
    Sprite_SetAnim((task->flags & FARM_MAP_SUB) == 0, task->clientSign, 1, ANIM_FOREVER);
    Sprite_SetPriority((task->flags & FARM_MAP_SUB) == 0, task->clientSign, 2);
    Sprite_SetOrder((task->flags & FARM_MAP_SUB) == 0, task->clientSign, 3);
}

/* 0x0228E108 finds the member under the cursor and lets it stand still, moves the two signs along with their members */
void FarmMap_UpdateMembers(FarmMapTask *task)
{
    Rect16 box;
    s32 selected;
    s32 i;
    s32 clientShown;
    s32 guestShown;
    s32 cursorX;
    s32 cursorY;

    guestShown = clientShown = 0;
    cursorX = task->cursorX - task->scrollX;
    cursorY = task->cursorY - task->scrollY;
    if (task->digimon == 0) {
        return;
    }
    selected = NO_MEMBER;
    for (i = 0; i < task->memberCount; i++) {
        box = Character_GetBox((task->flags & FARM_MAP_SUB) == 0, task->memberCharacters[i]);
        if (cursorX >= box.x && cursorY >= box.y && cursorX < box.x + box.w && cursorY < box.y + box.h) {
            selected = i;
            break;
        }
    }
    for (i = 0; i < task->memberCount; i++) {
        if (Digimon_GetFlags(FarmMap_FindMember(task, i)) & DIGIMON_GUEST) {
            box = Character_GetBox((task->flags & FARM_MAP_SUB) == 0, task->memberCharacters[i]);
            Sprite_SetPos((task->flags & FARM_MAP_SUB) == 0, task->guestSign, box.x + box.w, box.y);
            guestShown = 1;
        }
        if (Digimon_GetFlags(FarmMap_FindMember(task, i)) & DIGIMON_QUEST_CLIENT) {
            box = Character_GetBox((task->flags & FARM_MAP_SUB) == 0, task->memberCharacters[i]);
            Sprite_SetPos((task->flags & FARM_MAP_SUB) == 0, task->clientSign, box.x + box.w, box.y);
            clientShown = 1;
        }
    }
    if (guestShown == 0) {
        Sprite_SetPos((task->flags & FARM_MAP_SUB) == 0, task->guestSign, OFF_SCREEN, OFF_SCREEN);
    }
    if (clientShown == 0) {
        Sprite_SetPos((task->flags & FARM_MAP_SUB) == 0, task->clientSign, OFF_SCREEN, OFF_SCREEN);
    }
    if (task->selected == selected) {
        return;
    }
    if (task->selected != NO_MEMBER
        && (Digimon_GetFlags(FarmMap_FindMember(task, task->selected)) & DIGIMON_MATCHING_EGG) == 0) {
        Character_ResumeWander((task->flags & FARM_MAP_SUB) == 0, task->memberCharacters[task->selected]);
    }
    task->selected = selected;
    if (task->selected != NO_MEMBER
        && (Digimon_GetFlags(FarmMap_FindMember(task, task->selected)) & DIGIMON_MATCHING_EGG) == 0) {
        Character_StopWander((task->flags & FARM_MAP_SUB) == 0, task->memberCharacters[task->selected]);
    }
}

/* 0x0228E3D4 takes members and signs away */
void FarmMap_DeleteMembers(FarmMapTask *task)
{
    s32 i;

    if (task->digimon == 0) {
        return;
    }
    for (i = 0; i < task->memberCount; i++) {
        Character_Remove((task->flags & FARM_MAP_SUB) == 0, task->memberCharacters[i]);
        task->memberCharacters[i] = NO_CHARACTER;
    }
    task->digimon = 0;
    task->memberIds = 0;
    Sprite_Delete((task->flags & FARM_MAP_SUB) == 0, task->guestSign);
    task->guestSign = -1;
    Sprite_Delete((task->flags & FARM_MAP_SUB) == 0, task->clientSign);
    task->clientSign = -1;
}

/* 0x0228E484 makes the characters of the goods, one or two for each */
void FarmMap_CreateGoods(FarmMapTask *task)
{
    s32 i;
    s32 maxGoods;
    s16 place[2];
    s16 *pictures;
    s16 kind;
    SaveItem *record;

    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        task->goods->places[i].characterA = NO_CHARACTER;
        task->goods->places[i].characterB = NO_CHARACTER;
    }
    maxGoods = Terrain_GetMaxGoods(task->terrain);
    task->goods->count = 0;
    for (i = 0; i < maxGoods && task->goods->ids[i] != 0; i++) {
        task->goods->count++;
    }
    for (i = 0; i < task->goods->count; i++) {
        record = Goods_Find(task->goods->goods, task->goods->ids[i]);
        pictures = Goods_GetPictures(record->kind);
        kind = pictures[0];
        if (kind != -1) {
            Terrain_GetGoodsPos(task->terrain, i, place);
            task->goods->places[i].characterA = Character_Create((task->flags & FARM_MAP_SUB) == 0, kind, place[0], place[1],
                                                                 i + 10);
            Character_SetFlags((task->flags & FARM_MAP_SUB) == 0, task->goods->places[i].characterA, CHARACTER_STANDING);
            Character_SetOrder((task->flags & FARM_MAP_SUB) == 0, task->goods->places[i].characterA, 64);
        }
        kind = pictures[1];
        if (kind != -1) {
            Terrain_GetGoodsPos(task->terrain, i, place);
            task->goods->places[i].characterB = Character_Create((task->flags & FARM_MAP_SUB) == 0, kind, place[0], place[1],
                                                                 i + 10);
            Character_SetOrder((task->flags & FARM_MAP_SUB) == 0, task->goods->places[i].characterB, 64);
        }
    }
}

/* 0x0228E680 takes the characters of the goods away */
void FarmMap_DeleteGoods(FarmMapTask *task)
{
    s32 i;

    if (task->goods->goods != 0) {
        for (i = 0; i < task->goods->count; i++) {
            if (task->goods->places[i].characterA != NO_CHARACTER) {
                Character_Remove((task->flags & FARM_MAP_SUB) == 0, task->goods->places[i].characterA);
                task->goods->places[i].characterA = NO_CHARACTER;
            }
            if (task->goods->places[i].characterB != NO_CHARACTER) {
                Character_Remove((task->flags & FARM_MAP_SUB) == 0, task->goods->places[i].characterB);
                task->goods->places[i].characterB = NO_CHARACTER;
            }
        }
        task->goods->goods = 0;
        task->goods->ids = 0;
    }
}
