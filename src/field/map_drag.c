/* ov00 0x021FE6C8-0x021FEC98: the pen drags the map of the sub screen to look around. .bss 0x022141EC. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/save.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"

/* ---- constants ---- */

/* MapDragTask.state */
enum {
    DRAG_STATE_START = 0,
    DRAG_STATE_WAIT_RELEASE = 500,      /* until pen and keys are up */
    DRAG_STATE_WAIT_PEN = 501,
    DRAG_STATE_DRAG = 600,
    DRAG_STATE_RELEASED = 601,
    DRAG_STATE_GO_BACK = 700,           /* the view returns to where it was */
    DRAG_STATE_END = 701,
    DRAG_STATE_NOTHING = 10000          /* no code sets it */
};

/* MapDragTask.flags */
enum {
    DRAG_SOUND_PLAYED = 1
};

enum {
    IMAGE_DRAG = 0x1c9,                 /* stands at the pen while the map is dragged */
    KEYS_ANY = 0x2f0f,                  /* all but the directions */
    DRAG_SOUND_WAY = 128,               /* a sound after this way, a sum of squares */
    SOUND_DRAG_END = 0xe,
    NO_SPRITE = -1                      /* MapDragTask.sprite */
};

/* ---- types ---- */

/* A place on the map: whole pixels and 65536ths */
typedef union MapPosition {
    s32 all;
    struct {
        u16 frac;
        s16 whole;
    } part;
} MapPosition;

typedef struct MapDragTask {
    u8 pad0[0x1c];
    s32 state;          /* 0x1C: DRAG_STATE_ */
    u16 wait;           /* 0x20: frames; always 0 */
    u16 flags;          /* 0x22: DRAG_SOUND_PLAYED */
    s32 sprite;         /* 0x24: NO_SPRITE */
    s16 startX;         /* 0x28: the view before */
    s16 startY;         /* 0x2A */
    s16 baseX;          /* 0x2C: the view when the pen was at grabX, grabY */
    s16 baseY;          /* 0x2E */
    s16 grabX;          /* 0x30 */
    s16 grabY;          /* 0x32 */
    s16 penX;           /* 0x34: follows the pen by half the way in each frame */
    s16 penY;           /* 0x36 */
    s16 distance;       /* 0x38: way since the last sound */
    s16 released;       /* 0x3A: frames without the pen */
} MapDragTask;

/* ---- variables ---- */

/* 0x022141EC id of the task, 0 = none */
s32 sMapDragTask;

/* ---- functions ---- */

/* 0x021FE6C8 there is no task */
void MapDrag_Init(void)
{
    sMapDragTask = 0;
}

/* 0x021FE6DC starts the task with the map of the sub screen */
void MapDrag_Start(void)
{
    if (sMapDragTask == 0) {
        MapDragTask *task = Task_Create(MapDrag_Task, 302);
        task->state = DRAG_STATE_START;
        task->wait = 0;
        sMapDragTask = Task_GetId(task);
    }
}

/* 0x021FE724 the task: while the player walks about, the pen holds the map; the camera leaves the player, who cannot walk meanwhile.
 * When the pen is lifted the view goes back */
void MapDrag_Task(void)
{
    MapPosition scrollX;
    MapPosition scrollY;
    s16 mapW;
    s16 mapH;
    MapDragTask *task;
    s32 keys;
    s16 penX;
    s16 penY;
    s32 touch;
    s16 dx; /* also the way for the sound */
    s16 dy;
    s16 x;
    s16 y;

    task = Task_GetCurrent();
    touch = Touch_IsHeld();
    keys = Keys_Held();
    penX = Touch_GetX();
    penY = Touch_GetY();
    Map_GetScrollSub(&scrollX, &scrollY, &mapW, &mapH);
    if (task->wait != 0) {
        task->wait--;
        return;
    }

    switch (task->state) {
    case DRAG_STATE_START:
        task->distance = 0;
        task->released = 0;
        task->sprite = NO_SPRITE;
        task->flags = 0;
        task->state = DRAG_STATE_WAIT_RELEASE;
        break;
    case DRAG_STATE_WAIT_RELEASE:
        if (touch != 0) {
            return;
        }
        if ((keys & KEYS_ANY) == 0) {
            task->state++;
        }
        break;
    case DRAG_STATE_WAIT_PEN:
        if (Flag_Test(FLAG_PLAYER_STOPPED) != 0) {
            return;
        }
        if (touch == 0) {
            return;
        }
        if (Script_GetVar(SCRIPT_VAR_MODE) != SCRIPT_MODE_WALK) {
            return;
        }
        task->flags &= ~DRAG_SOUND_PLAYED;
        Flag_Set(FLAG_PLAYER_STOPPED);
        task->sprite = Sprite_CreateWithAnimSub(IMAGE_DRAG, OFF_SCREEN, OFF_SCREEN, 0, 0, 0, 0, 0);
        Sprite_SetAnimSub(task->sprite, 0, 1);
        task->startX = scrollX.part.whole;
        task->startY = scrollY.part.whole;
        task->baseX = scrollX.part.whole;
        task->baseY = scrollY.part.whole;
        task->grabX = penX;
        task->grabY = penY;
        task->penX = penX;
        task->penY = penY;
        Character_ClearFlagsSub(0, CHARACTER_HAS_CAMERA);
        task->state = DRAG_STATE_DRAG;
        /* fall through */
    case DRAG_STATE_DRAG:
        if (Script_GetVar(SCRIPT_VAR_MODE) != SCRIPT_MODE_WALK || Flag_Test(FLAG_AREAS_OFF) != 0) {
            Map_ScrollToSub(task->startX, task->startY, SCROLL_AT_ONCE);
            Character_AddFlagsSub(0, CHARACTER_HAS_CAMERA);
            Sprite_DeleteSub(task->sprite);
            task->sprite = NO_SPRITE;
            task->state = DRAG_STATE_WAIT_RELEASE;
            return;
        }
        if (touch == 0) {
            task->released++;
            if (task->released > 0) {
                Sprite_SetPosSub(task->sprite, OFF_SCREEN, OFF_SCREEN);
                task->state++;
                return;
            }
        } else {
            task->released = 0;
        }
        dx = (penX - task->penX) / 2;
        dy = (penY - task->penY) / 2;
        task->penX += dx;
        task->penY += dy;
        Sprite_SetPosSub(task->sprite, (u16)task->penX, (u16)task->penY); /* the ROM loads them without sign */
        x = task->baseX - (task->penX - task->grabX);
        y = task->baseY - (task->penY - task->grabY);
        if (x < 0 || x > mapW * 8 - SCREEN_WIDTH) {
            task->grabX = task->penX;
            task->baseX = scrollX.part.whole;
        }
        if (y < 0 || y > mapH * 8 - SCREEN_HEIGHT) {
            task->grabY = task->penY;
            task->baseY = scrollY.part.whole;
        }
        Map_ScrollToSub(x, y, SCROLL_AT_ONCE);
        dx = dx * dx + dy * dy;
        if (dx > 0 && dx < 4) {
            dx = 4;
        }
        task->distance += dx;
        if (task->distance > DRAG_SOUND_WAY) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->distance = 0;
        }
        if ((task->flags & DRAG_SOUND_PLAYED) == 0) {
            task->flags |= DRAG_SOUND_PLAYED;
            Sound_PlayEffect(SOUND_CONFIRM);
        }
        break;
    case DRAG_STATE_RELEASED:
        if (touch != 0) {
            return;
        }
        if ((keys & KEYS_ANY) != 0) {
            return;
        }
        if ((task->flags & DRAG_SOUND_PLAYED) != 0) {
            Sound_PlayEffect(SOUND_DRAG_END);
        }
        task->state = DRAG_STATE_GO_BACK;
        break;
    case DRAG_STATE_GO_BACK:
        dx = (task->startX - scrollX.part.whole) * 80 / 100;
        dy = (task->startY - scrollY.part.whole) * 80 / 100;
        Map_ScrollToSub(task->startX - dx, task->startY - dy, SCROLL_AT_ONCE);
        if (dx != 0 || dy != 0) {
            return;
        }
        task->state++;
        break;
    case DRAG_STATE_END:
        Character_AddFlagsSub(0, CHARACTER_HAS_CAMERA);
        if (task->sprite != NO_SPRITE) {
            Sprite_DeleteSub(task->sprite);
            task->sprite = NO_SPRITE;
        }
        Flag_Clear(FLAG_PLAYER_STOPPED);
        task->state = DRAG_STATE_WAIT_RELEASE;
        break;
    case DRAG_STATE_NOTHING:
        break;
    }
}

/* 0x021FEC4C ends the task. An oddity of the original: it takes the sprite from the task that runs just now, not from its own */
void MapDrag_End(void)
{
    MapDragTask *task;

    if (sMapDragTask == 0) {
        return;
    }
    task = Task_GetCurrent();
    if (task->sprite != NO_SPRITE) {
        Sprite_DeleteSub(task->sprite);
    }
    Task_EndById(sMapDragTask);
    sMapDragTask = 0;
}
