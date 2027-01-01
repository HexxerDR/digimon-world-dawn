/* arm9 0x020E05B8-0x020E0DD8, 9 functions: 48 pieces that slide over a screen and cover it, or slide away again (script command
 * slide_begin), and the battle against the player of another console (LINK_JOB_BATTLE). */
#include "types.h"
#include "shared/battle.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/save.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* Flags of SlidePieces_Start */
enum {
    SLIDE_MAIN = 1,             /* on the main screen, else sub screen */
    SLIDE_SPEED_UP = 2,         /* starts slow and gets faster, else the other way round */
    SLIDE_COVER = 4,            /* from outside to the places on the screen, else away from them */
    SLIDE_OTHER_ANIM = 0x10,    /* the other animation of the image */
    SLIDE_KEEP_Y = 0x20,        /* with SLIDE_COVER: starts at the height of the place, so it moves only sideways */
    SLIDE_KEEP_X = 0x40         /* the same: moves only up or down */
};

enum {
    PIECES = 48,                /* 8 x 6 of 32 x 32 pixels */
    IMAGE_SLIDE_PIECE = 0xde,
    PIECE_ARRIVED = -1          /* SlideTask.delays */
};

/* SlideTask.state */
enum {
    SLIDE_LOAD = 0,
    SLIDE_SET_PATHS = 500,
    SLIDE_MOVING = 600,
    SLIDE_OVER = 10000
};

/* LinkBattleTask.state */
enum {
    LINK_BATTLE_HEAL = 0,
    LINK_BATTLE_PROFILES = 100,
    LINK_BATTLE_WAIT_PROFILES = 101,
    LINK_BATTLE_CHOOSE_TEAM = 200,
    LINK_BATTLE_WAIT_TEAM = 201,
    LINK_BATTLE_FADE_OUT = 300,
    LINK_BATTLE_WAIT_FADE = 301,
    LINK_BATTLE_START = 302,
    LINK_BATTLE_WAIT_BATTLE = 303,
    LINK_BATTLE_END = 500
};

enum {
    MUSIC_LINK_BATTLE = 0x15,
    LINK_BATTLE_BACKGROUND = 0x40,
    TEAM_CHOSEN = 1,            /* LinkBattleSetup_GetResult: both are ready; 2 = broken off */
    COLOR_WHITE = 0x7fff
};

/* Bytes of the battle's work area (Battle of battle.c), which stays after the battle */
enum {
    BATTLE_OUTCOME = 0x703d,    /* 0 = won, 1 = lost, 2 = fled */
    BATTLE_AGAIN = 0x74c1       /* 1 = both players want another battle */
};

/* ---- types ---- */

/* One way a piece slides, 0x0c bytes */
typedef struct SlidePath {
    s16 steps;
    s16 delay;                  /* frames; < 0: random below -delay */
    s16 x0;                     /* place on the screen */
    s16 y0;
    s16 x1;                     /* place outside */
    s16 y1;
} SlidePath;

/* Object of SlidePieces_Task */
typedef struct SlideTask {
    u8 pad0[0x1c];
    s16 state;                  /* 0x1c: SLIDE_LOAD to SLIDE_OVER */
    s16 wait;                   /* 0x1e: frames */
    s16 pattern;                /* 0x20: 0 to 3, part of gSlidePaths */
    u8 pad22[2];
    Curve *curves;              /* 0x24: one for each piece */
    s16 *sprites;               /* 0x28 */
    s16 *delays;                /* 0x2c: frames until the piece starts, PIECE_ARRIVED = it is there */
    u16 palette;                /* 0x30 */
    u16 flags;                  /* 0x32: SLIDE_ */
    void *setPos;               /* 0x34: Sprite_SetPosMain or Sprite_SetPosSub */
    void (*deleteSprite)(s32 sprite); /* 0x38 */
} SlideTask;

/* Object of LinkBattleJob_Task */
typedef struct LinkBattleTask {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10: LinkBattleJob_End */
    u8 pad14[8];
    s32 state;                  /* 0x1c: LINK_BATTLE_ */
} LinkBattleTask;

/* ---- the functions of this file ---- */

void SlidePieces_Task(void);
void LinkBattleJob_Init(LinkBattleTask *task);
void LinkBattleJob_End(void);
void LinkBattleJob_Task(void);

/* ---- tables and variables ---- */

/* 0x0211C3D0 Four patterns of 48 pieces (generated from the ROM) */
const SlidePath gSlidePaths[4 * PIECES] = {
    { 16, -20, 0, 0, 0, -200 }, { 16, -20, 32, 0, 32, -200 }, { 16, -20, 64, 0, 64, -200 }, { 16, -20, 96, 0, 96, -200 },
    { 16, -20, 128, 0, 128, -200 }, { 16, -20, 160, 0, 160, -200 }, { 16, -20, 192, 0, 192, -200 }, { 16, -20, 224, 0, 224, -200 },
    { 16, -18, 0, 32, 0, -168 }, { 16, -18, 32, 32, 32, -168 }, { 16, -18, 64, 32, 64, -168 }, { 16, -18, 96, 32, 96, -168 },
    { 16, -18, 128, 32, 128, -168 }, { 16, -18, 160, 32, 160, -168 }, { 16, -18, 192, 32, 192, -168 }, { 16, -18, 224, 32, 224, -168 },
    { 16, -16, 0, 64, 0, -136 }, { 16, -16, 32, 64, 32, -136 }, { 16, -16, 64, 64, 64, -136 }, { 16, -16, 96, 64, 96, -136 },
    { 16, -16, 128, 64, 128, -136 }, { 16, -16, 160, 64, 160, -136 }, { 16, -16, 192, 64, 192, -136 }, { 16, -16, 224, 64, 224, -136 },
    { 16, -14, 0, 96, 0, -104 }, { 16, -14, 32, 96, 32, -104 }, { 16, -14, 64, 96, 64, -104 }, { 16, -14, 96, 96, 96, -104 },
    { 16, -14, 128, 96, 128, -104 }, { 16, -14, 160, 96, 160, -104 }, { 16, -14, 192, 96, 192, -104 }, { 16, -14, 224, 96, 224, -104 },
    { 16, -12, 0, 128, 0, -72 }, { 16, -12, 32, 128, 32, -72 }, { 16, -12, 64, 128, 64, -72 }, { 16, -12, 96, 128, 96, -72 },
    { 16, -12, 128, 128, 128, -72 }, { 16, -12, 160, 128, 160, -72 }, { 16, -12, 192, 128, 192, -72 }, { 16, -12, 224, 128, 224, -72 },
    { 16, -10, 0, 160, 0, -40 }, { 16, -10, 32, 160, 32, -40 }, { 16, -10, 64, 160, 64, -40 }, { 16, -10, 96, 160, 96, -40 },
    { 16, -10, 128, 160, 128, -40 }, { 16, -10, 160, 160, 160, -40 }, { 16, -10, 192, 160, 192, -40 }, { 16, -10, 224, 160, 224, -40 },
    { 16, -20, 0, 0, 0, 200 }, { 16, -20, 32, 0, 32, 200 }, { 16, -20, 64, 0, 64, 200 }, { 16, -20, 96, 0, 96, 200 },
    { 16, -20, 128, 0, 128, 200 }, { 16, -20, 160, 0, 160, 200 }, { 16, -20, 192, 0, 192, 200 }, { 16, -20, 224, 0, 224, 200 },
    { 16, -18, 0, 32, 0, 232 }, { 16, -18, 32, 32, 32, 232 }, { 16, -18, 64, 32, 64, 232 }, { 16, -18, 96, 32, 96, 232 },
    { 16, -18, 128, 32, 128, 232 }, { 16, -18, 160, 32, 160, 232 }, { 16, -18, 192, 32, 192, 232 }, { 16, -18, 224, 32, 224, 232 },
    { 16, -16, 0, 64, 0, 264 }, { 16, -16, 32, 64, 32, 264 }, { 16, -16, 64, 64, 64, 264 }, { 16, -16, 96, 64, 96, 264 },
    { 16, -16, 128, 64, 128, 264 }, { 16, -16, 160, 64, 160, 264 }, { 16, -16, 192, 64, 192, 264 }, { 16, -16, 224, 64, 224, 264 },
    { 16, -14, 0, 96, 0, 296 }, { 16, -14, 32, 96, 32, 296 }, { 16, -14, 64, 96, 64, 296 }, { 16, -14, 96, 96, 96, 296 },
    { 16, -14, 128, 96, 128, 296 }, { 16, -14, 160, 96, 160, 296 }, { 16, -14, 192, 96, 192, 296 }, { 16, -14, 224, 96, 224, 296 },
    { 16, -12, 0, 128, 0, 328 }, { 16, -12, 32, 128, 32, 328 }, { 16, -12, 64, 128, 64, 328 }, { 16, -12, 96, 128, 96, 328 },
    { 16, -12, 128, 128, 128, 328 }, { 16, -12, 160, 128, 160, 328 }, { 16, -12, 192, 128, 192, 328 }, { 16, -12, 224, 128, 224, 328 },
    { 16, -10, 0, 160, 0, 360 }, { 16, -10, 32, 160, 32, 360 }, { 16, -10, 64, 160, 64, 360 }, { 16, -10, 96, 160, 96, 360 },
    { 16, -10, 128, 160, 128, 360 }, { 16, -10, 160, 160, 160, 360 }, { 16, -10, 192, 160, 192, 360 }, { 16, -10, 224, 160, 224, 360 },
    { 16, -20, 0, 0, -300, 0 }, { 16, -18, 32, 0, -268, 0 }, { 16, -16, 64, 0, -236, 0 }, { 16, -14, 96, 0, -204, 0 },
    { 16, -12, 128, 0, -172, 0 }, { 16, -10, 160, 0, -140, 0 }, { 16, -8, 192, 0, -108, 0 }, { 16, -6, 224, 0, -76, 0 },
    { 16, -20, 0, 32, -300, 32 }, { 16, -18, 32, 32, -268, 32 }, { 16, -16, 64, 32, -236, 32 }, { 16, -14, 96, 32, -204, 32 },
    { 16, -12, 128, 32, -172, 32 }, { 16, -10, 160, 32, -140, 32 }, { 16, -8, 192, 32, -108, 32 }, { 16, -6, 224, 32, -76, 32 },
    { 16, -20, 0, 64, -300, 64 }, { 16, -18, 32, 64, -268, 64 }, { 16, -16, 64, 64, -236, 64 }, { 16, -14, 96, 64, -204, 64 },
    { 16, -12, 128, 64, -172, 64 }, { 16, -10, 160, 64, -140, 64 }, { 16, -8, 192, 64, -108, 64 }, { 16, -6, 224, 64, -76, 64 },
    { 16, -20, 0, 96, -300, 96 }, { 16, -18, 32, 96, -268, 96 }, { 16, -16, 64, 96, -236, 96 }, { 16, -14, 96, 96, -204, 96 },
    { 16, -12, 128, 96, -172, 96 }, { 16, -10, 160, 96, -140, 96 }, { 16, -8, 192, 96, -108, 96 }, { 16, -6, 224, 96, -76, 96 },
    { 16, -20, 0, 128, -300, 128 }, { 16, -18, 32, 128, -268, 128 }, { 16, -16, 64, 128, -236, 128 }, { 16, -14, 96, 128, -204, 128 },
    { 16, -12, 128, 128, -172, 128 }, { 16, -10, 160, 128, -140, 128 }, { 16, -8, 192, 128, -108, 128 }, { 16, -6, 224, 128, -76, 128 },
    { 16, -20, 0, 160, -300, 160 }, { 16, -18, 32, 160, -268, 160 }, { 16, -16, 64, 160, -236, 160 }, { 16, -14, 96, 160, -204, 160 },
    { 16, -12, 128, 160, -172, 160 }, { 16, -10, 160, 160, -140, 160 }, { 16, -8, 192, 160, -108, 160 }, { 16, -6, 224, 160, -76, 160 },
    { 16, -20, 0, 0, 300, 0 }, { 16, -18, 32, 0, 332, 0 }, { 16, -16, 64, 0, 364, 0 }, { 16, -14, 96, 0, 396, 0 },
    { 16, -12, 128, 0, 428, 0 }, { 16, -10, 160, 0, 460, 0 }, { 16, -8, 192, 0, 492, 0 }, { 16, -6, 224, 0, 524, 0 },
    { 16, -20, 0, 32, 300, 32 }, { 16, -18, 32, 32, 332, 32 }, { 16, -16, 64, 32, 364, 32 }, { 16, -14, 96, 32, 396, 32 },
    { 16, -12, 128, 32, 428, 32 }, { 16, -10, 160, 32, 460, 32 }, { 16, -8, 192, 32, 492, 32 }, { 16, -6, 224, 32, 524, 32 },
    { 16, -20, 0, 64, 300, 64 }, { 16, -18, 32, 64, 332, 64 }, { 16, -16, 64, 64, 364, 64 }, { 16, -14, 96, 64, 396, 64 },
    { 16, -12, 128, 64, 428, 64 }, { 16, -10, 160, 64, 460, 64 }, { 16, -8, 192, 64, 492, 64 }, { 16, -6, 224, 64, 524, 64 },
    { 16, -20, 0, 96, 300, 96 }, { 16, -18, 32, 96, 332, 96 }, { 16, -16, 64, 96, 364, 96 }, { 16, -14, 96, 96, 396, 96 },
    { 16, -12, 128, 96, 428, 96 }, { 16, -10, 160, 96, 460, 96 }, { 16, -8, 192, 96, 492, 96 }, { 16, -6, 224, 96, 524, 96 },
    { 16, -20, 0, 128, 300, 128 }, { 16, -18, 32, 128, 332, 128 }, { 16, -16, 64, 128, 364, 128 }, { 16, -14, 96, 128, 396, 128 },
    { 16, -12, 128, 128, 428, 128 }, { 16, -10, 160, 128, 460, 128 }, { 16, -8, 192, 128, 492, 128 }, { 16, -6, 224, 128, 524, 128 },
    { 16, -20, 0, 160, 300, 160 }, { 16, -18, 32, 160, 332, 160 }, { 16, -16, 64, 160, 364, 160 }, { 16, -14, 96, 160, 396, 160 },
    { 16, -12, 128, 160, 428, 160 }, { 16, -10, 160, 160, 460, 160 }, { 16, -8, 192, 160, 492, 160 }, { 16, -6, 224, 160, 524, 160 },
};

/* 0x021FA894 id of the task of the link battle, 0 = none */
u32 gLinkBattleJobTask;

/* ---- functions ---- */

/* 0x020E05B8 pattern: 0 to 3, part of gSlidePaths; palette: of the pieces; flags: SLIDE_MAIN and its sisters. Answers the task's id */
u32 SlidePieces_Start(s16 pattern, u16 palette, u16 flags)
{
    SlideTask *task = Task_Create(SlidePieces_Task, 0x10b);

    task->pattern = pattern;
    task->palette = palette;
    task->flags = flags;
    task->state = SLIDE_LOAD;
    task->wait = 0;
    return Task_GetId(task);
}

/* 0x020E05FC the task: makes the sprites, then moves each one along its curve after its own delay. The pieces stay where they arrive
 * until SlidePieces_Delete */
void SlidePieces_Task(void)
{
    SlideTask *task = Task_GetCurrent();
    s32 i;
    s32 arrived;
    s32 value;                  /* a sprite or a delay */
    s32 moving;
    s16 anim;
    const SlidePath *path;
    s16 points[6];              /* x and y of the start, of the point that bends the way and of the end */

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case SLIDE_LOAD:
        if (task->flags & SLIDE_MAIN) {
            task->setPos = Sprite_SetPosMain;
            task->deleteSprite = Sprite_DeleteMain;
        } else {
            task->setPos = Sprite_SetPosSub;
            task->deleteSprite = Sprite_DeleteSub;
        }

        task->curves = HeapAlloc(PIECES * sizeof(Curve), 4);
        task->sprites = HeapAlloc(PIECES * sizeof(s16), 4);
        task->delays = HeapAlloc(PIECES * sizeof(s16), 4);

        anim = (task->flags & SLIDE_OTHER_ANIM) != 0;
        for (i = 0; i < PIECES; i++) {
            if (task->flags & SLIDE_MAIN) {
                value = Sprite_CreateWithAnimMain(IMAGE_SLIDE_PIECE, OFF_SCREEN, OFF_SCREEN, task->palette, 0, 1, 0, anim);
            } else {
                value = Sprite_CreateWithAnimSub(IMAGE_SLIDE_PIECE, OFF_SCREEN, OFF_SCREEN, task->palette, 0, 1, 0, anim);
            }
            task->sprites[i] = (s16)value;
        }
        task->state = SLIDE_SET_PATHS;
        /* fall through */
    case SLIDE_SET_PATHS:
        path = gSlidePaths + task->pattern * PIECES;
        for (i = 0; i < PIECES; i++) {
            if (task->flags & SLIDE_COVER) {
                points[0] = path->x1;
                points[1] = path->y1;
                points[4] = path->x0;
                points[5] = path->y0;
            } else {
                points[0] = path->x0;
                points[1] = path->y0;
                points[4] = path->x1;
                points[5] = path->y1;
            }
            if (task->flags & SLIDE_COVER) {
                if (task->flags & SLIDE_KEEP_Y) {
                    points[1] = points[5];
                }
                if (task->flags & SLIDE_KEEP_X) {
                    points[0] = points[4];
                }
            }
            if (task->flags & SLIDE_SPEED_UP) {
                points[2] = points[0];
                points[3] = points[1];
            } else {
                points[2] = points[4];
                points[3] = points[5];
            }
            if (path->delay < 0) {
                task->delays[i] = Random_Below(-path->delay);
            } else {
                task->delays[i] = path->delay;
            }
            Curve_Start(path->steps, points, &task->curves[i]);
            path++;
            value = task->sprites[i];
            ((void (*)(s32, u16, u16))task->setPos)(value, points[0], points[1]);
        }
        task->state = SLIDE_MOVING;
        return;
    case SLIDE_MOVING:
        arrived = 0;
        for (i = 0; i < PIECES; i++) {
            value = task->delays[i];
            if (value > 0) {
                task->delays[i] = (s16)(value - 1);
            } else if (value != PIECE_ARRIVED) {
                moving = Curve_Step(&task->curves[i]);
                value = task->sprites[i];
                ((void (*)(s32, s16, s16))task->setPos)(value, task->curves[i].x, task->curves[i].y);
                if (moving == 0) {
                    task->delays[i] = PIECE_ARRIVED;
                }
            } else {
                arrived++;
            }
        }
        if (arrived == PIECES) {
            task->state = SLIDE_OVER;
        }
        return;
    case SLIDE_OVER:
        break;
    }
}

/* 0x020E0A18 1 = all pieces have arrived, or there is no such task */
s32 SlidePieces_IsOver(u32 id)
{
    SlideTask *task = Task_GetById(id);

    return task == 0 || task->state == SLIDE_OVER;
}

/* 0x020E0A40 takes the pieces away and ends the task */
void SlidePieces_Delete(u32 id)
{
    SlideTask *task = Task_GetById(id);
    s32 i;

    for (i = 0; i < PIECES; i++) {
        task->deleteSprite(task->sprites[i]);
    }
    HeapFree(task->curves);
    HeapFree(task->sprites);
    HeapFree(task->delays);
    Task_End(task);
}

/* 0x020E0AE0 starts the battle against the player of the other console (LINK_JOB_BATTLE in gLinkJobStarts); the two are connected
 * already */
void LinkBattleJob_Start(void)
{
    LinkBattleTask *task = Task_Create(LinkBattleJob_Task, 0x110);

    task->onEnd = LinkBattleJob_End;
    LinkBattleJob_Init(task);
    gLinkBattleJobTask = Task_GetId(task);
}

/* 0x020E0B20 1 = the task of the battle has ended */
s32 LinkBattleJob_IsOver(void)
{
    return gLinkBattleJobTask == 0;
}

/* 0x020E0B3C loads the overlays of the battle in the place of the maps */
void LinkBattleJob_Init(LinkBattleTask *task)
{
    EquipCache_Clear();
    Overlay_Load(OVERLAY_OV01);
    Overlay_Load(OVERLAY_BATTLE);
    task->state = LINK_BATTLE_HEAL;
}

/* 0x020E0B64 end function of the task: the overlays of the maps come back */
void LinkBattleJob_End(void)
{
    Task_GetCurrent();
    Screen_ClearMain();
    Screen_ClearSub();
    Overlay_Load(OVERLAY_MAP);
    Overlay_Load(OVERLAY_OV04_ALIAS);
    gLinkBattleJobTask = 0;
}

/* 0x020E0B98 the task: shows the profiles of both players, lets them choose their teams and starts the battle; again from the teams on
 * as long as both want another one. SCRIPT_VAR_BATTLE_OUTCOME tells how the last one ended */
void LinkBattleJob_Task(void)
{
    LinkBattleTask *task = Task_GetCurrent();
    s32 answer;
    u8 *battle;

    switch (task->state) {
    case LINK_BATTLE_HEAL:
        Party_HealAll();
        task->state = LINK_BATTLE_PROFILES;
        break;
    case LINK_BATTLE_PROFILES:
        Sound_PlayMusic(MUSIC_MENU);
        ProfileExchange_Start(0);
        task->state = LINK_BATTLE_WAIT_PROFILES;
        break;
    case LINK_BATTLE_WAIT_PROFILES:
        if (ProfileExchange_IsOver() != 0) {
            if (Link_HasFailed() == 1) {
                task->state = LINK_BATTLE_END;
            } else {
                task->state = LINK_BATTLE_CHOOSE_TEAM;
            }
        }
        break;
    case LINK_BATTLE_CHOOSE_TEAM:
        Sound_PlayMusic(MUSIC_MENU);
        LinkBattleSetup_Start();
        task->state = LINK_BATTLE_WAIT_TEAM;
        break;
    case LINK_BATTLE_WAIT_TEAM:
        answer = LinkBattleSetup_GetResult();
        if (answer != 0) {
            if (answer == TEAM_CHOSEN) {
                task->state = LINK_BATTLE_FADE_OUT;
            } else {
                task->state = LINK_BATTLE_END;
            }
        }
        break;
    case LINK_BATTLE_FADE_OUT:
        Screen_FadeOutMain(COLOR_WHITE, 0, 4);
        Screen_FadeOutSub(COLOR_WHITE, 0, 4);
        Sound_PlayEffect(SOUND_BATTLE_START);
        task->state = LINK_BATTLE_WAIT_FADE;
        break;
    case LINK_BATTLE_WAIT_FADE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1 || Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        Palette_LockMain();
        Palette_LockSub();
        task->state = LINK_BATTLE_START;
        break;
    case LINK_BATTLE_START:
        BattleSetup_SetFlags(BATTLE_FLAG_LINK | BATTLE_FLAG_ACTIVE_ONLY | BATTLE_FLAG_NOT_RANDOM | BATTLE_FLAG_NO_REWARDS);
        BattleSetup_SetBackground(LINK_BATTLE_BACKGROUND);
        BattleSetup_SetMusic(MUSIC_LINK_BATTLE);
        Battle_Start(0);
        task->state = LINK_BATTLE_WAIT_BATTLE;
        break;
    case LINK_BATTLE_WAIT_BATTLE:
        answer = Battle_GetResult();
        if (answer != BATTLE_RUNNING) {
            Screen_ClearMain();
            Screen_ClearSub();
            if (answer == BATTLE_ENDED) {
                battle = Battle_Get();
                if (battle[BATTLE_AGAIN] == 1) {
                    task->state = LINK_BATTLE_CHOOSE_TEAM;
                } else {
                    Script_SetVar(SCRIPT_VAR_BATTLE_OUTCOME, battle[BATTLE_OUTCOME]);
                    task->state = LINK_BATTLE_END;
                }
            } else {
                task->state = LINK_BATTLE_END;
            }
        }
        break;
    case LINK_BATTLE_END:
        Task_End(Task_GetCurrent());
        break;
    }
}
