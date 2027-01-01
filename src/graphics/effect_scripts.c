/* Overlay 1, third file: 0x021FEFCC-0x02200030, 23 functions. The scripts of /dat/wz: they play the background effects of
 * background_effects.c together with sprites, sounds, fades and scrolling. The battle plays one for a move. */
#include "types.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/sound.h"
#include "shared/sprites.h"

/* Commands of the scripts, numbers of 16 bits with their parameters behind them. The slots are those of BgEffect_PlayMain and
 * EffectSprite_CreateMain */
enum {
    EFFECT_CMD_LOAD_MAIN = 0,           /* effect, set of tiles, palette */
    EFFECT_CMD_LOAD_SUB = 1,
    EFFECT_CMD_UNLOAD_MAIN = 2,         /* effect */
    EFFECT_CMD_UNLOAD_SUB = 3,
    EFFECT_CMD_PLAY_MAIN = 4,           /* effect, set of tiles, x, y, rounds, slot */
    EFFECT_CMD_PLAY_SUB = 5,
    EFFECT_CMD_SPRITE_MAIN = 6,         /* image, palette, x, y, animation, slot */
    EFFECT_CMD_SPRITE_SUB = 7,
    EFFECT_CMD_WAIT_MAIN = 8,           /* slot: until the background effect is over */
    EFFECT_CMD_WAIT_SUB = 9,
    EFFECT_CMD_WAIT_SPRITE = 10,        /* slot, main screen */
    EFFECT_CMD_WAIT = 11,               /* frames */
    EFFECT_CMD_SET_BRIGHTNESS = 12,     /* brightness */
    EFFECT_CMD_FADE = 13,               /* brightness: goes there in steps of 1 */
    EFFECT_CMD_WAIT_FADE = 14,
    EFFECT_CMD_MUSIC = 15,              /* music */
    EFFECT_CMD_STOP_MUSIC = 16,
    EFFECT_CMD_SOUND = 17,              /* sound */
    EFFECT_CMD_STOP_SOUND = 18,
    EFFECT_CMD_USE_OFFSET = 19,
    EFFECT_CMD_IGNORE_OFFSET = 20,
    EFFECT_CMD_SCROLL_MAIN = 21,        /* x, y: background 0 */
    EFFECT_CMD_SCROLL_SUB = 22,
    EFFECT_CMD_SCROLL_BY_MAIN = 23,     /* x, y */
    EFFECT_CMD_SCROLL_BY_SUB = 24,
    EFFECT_CMD_RESET_SCROLL_MAIN = 25,
    EFFECT_CMD_RESET_SCROLL_SUB = 26,
    EFFECT_CMD_END = 27,
    EFFECT_CMD_JUMP = 28,               /* distance in bytes, 32 bits */
    EFFECT_CMD_NOTHING = 29,            /* only goes on to the next command */
    EFFECT_CMD_IF_FLAG = 30             /* flag, 1 = if it is set or 0 = if not, distance in bytes to go if that is not so (32 bits) */
};

enum {
    EFFECT_SPRITES = 16,                /* slots of a screen */
    SCRIPTS_PER_FILE = 100,
    SPRITE_COLORS = 0x80,               /* the script changes the brightness of so many colours, from the first one on */
    NO_SCRIPT_LIMIT = 0xffff            /* EffectScript_Start: the script ends with EFFECT_CMD_END */
};

/* EffectSprite.flags */
enum {
    EFFECT_IN_USE = 1,
    EFFECT_DELETE_LATER = 0x10000000    /* the task deletes it; nothing sets this */
};

/* One slot of the two lists of sprites */
typedef struct {
    s16 x;
    s16 y;
    u32 flags;
    s32 slot;
    s32 sprite;
} EffectSprite;

typedef struct {
    u32 unused;                 /* only cleared */
    void *task;                 /* of EffectSprite_Task */
} EffectSpriteState;

/* What the running script has set */
typedef struct {
    s16 scrollYSub;
    s16 scrollXSub;
    s16 scrollXMain;
    s16 brightness;
    s16 scrollYMain;
    void *fadeTask;             /* 0x0c: task of EffectScript_FadeTask, or 0 */
    void *file;                 /* 0x10: loaded file with up to 100 scripts */
    u8 *script;                 /* 0x14 */
    void *task;                 /* 0x18: task of EffectScript_Task, or 0 */
    s32 taskId;                 /* 0x1c */
} EffectScriptState;

/* The task of EffectScript_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s16 *script;                /* 0x1c */
    u16 length;                 /* 0x20: the task ends when position reaches it; always NO_SCRIPT_LIMIT */
    s16 position;               /* 0x22: of the next command */
    s16 timer;                  /* 0x24 */
} EffectScriptTask;

/* The task of EffectScript_FadeTask */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s16 goal;                   /* 0x1c: brightness at the end */
    s16 step;                   /* 0x1e: 1 or -1 */
    s16 first;                  /* 0x20: first colour */
    s16 count;                  /* 0x22: number of colours */
} EffectFadeTask;

typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
} TaskHead;

void EffectScript_OnTaskEnd(void);
void EffectScript_Start(void *script, u16 length);
void EffectScript_Stop(void);
void EffectScript_Task(void);
s32 EffectScript_Step(void);
void EffectScript_Fade(u16 first, u16 count, s32 brightness);
void EffectScript_FadeTask(void);
void EffectScript_OnFadeEnd(void);
u8 EffectScript_IsFadeDone(void);
void EffectSprite_CreateMain(u16 image, u16 palette, s16 x, s16 y, u16 anim, u32 slot);
void EffectSprite_CreateSub(u16 image, u16 palette, s16 x, s16 y, u16 anim, u32 slot);
void EffectSprite_DeleteMain(s32 slot);
void EffectSprite_DeleteSub(s32 slot);
void EffectSprite_DeleteAllMain(void);
void EffectSprite_OnTaskEnd(void);
void EffectSprite_Task(void);
u8 EffectSprite_IsDoneMain(u32 slot);

/* .data 0x02207524 name of a file: its number and "d" */
char sEffectScriptFileFormat[4] = "%dd";
/* 0x02207528 */
char sEffectScriptFolder[0x18] = "/dat/wz/";

/* 0x02227D1C .bss */
EffectSprite sEffectSpritesMain[EFFECT_SPRITES];
/* 0x02227C1C */
EffectSprite sEffectSpritesSub[EFFECT_SPRITES];
/* 0x02227C14 */
EffectSpriteState sEffectSpriteState;
/* 0x02227BF4 */
EffectScriptState sEffectScript;

/* 0x021FEFCC no script runs, no scroll, normal brightness */
void EffectScript_Init(void)
{
    if (Module_IsReady(MODULE_EFFECT_SCRIPT) != 0) {
        return;
    }
    Module_SetReady(MODULE_EFFECT_SCRIPT);
    sEffectScript.taskId = NO_TASK;
    sEffectScript.task = 0;
    sEffectScript.file = 0;
    sEffectScript.fadeTask = 0;
    sEffectScript.brightness = 0;
    sEffectScript.scrollXMain = 0;
    sEffectScript.scrollYMain = 0;
    sEffectScript.scrollXSub = 0;
    sEffectScript.scrollYSub = 0;
}

/* 0x021FF020 frees the file */
void EffectScript_OnTaskEnd(void)
{
    void *file;

    sEffectScript.taskId = NO_TASK;
    sEffectScript.task = 0;
    file = sEffectScript.file;
    if (file != 0) {
        HeapFree(file);
        sEffectScript.file = 0;
    }
    Module_ClearReady(MODULE_EFFECT_SCRIPT);
}

/* 0x021FF07C loads a script and starts it. A file has a table of the places of its scripts in front */
void EffectScript_Play(u16 id)
{
    char name[12];
    char path[0x40];
    u8 *file;
    u8 *script;

    EffectScript_Init();
    OS_SPrintf(name, sEffectScriptFileFormat, id / SCRIPTS_PER_FILE);
    String_Join(path, sEffectScriptFolder, name);
    file = File_LoadTemp(path);
    script = file + ((s32 *)file)[id % SCRIPTS_PER_FILE];
    sEffectScript.script = script;
    sEffectScript.file = file;
    EffectScript_Start(script, NO_SCRIPT_LIMIT);
}

/* 0x021FF118 starts the task, unless one runs already */
void EffectScript_Start(void *script, u16 length)
{
    EffectScriptTask *task;

    if (sEffectScript.task != 0) {
        return;
    }
    task = Task_Create(EffectScript_Task, 0x123);
    sEffectScript.taskId = Task_GetId(task);
    sEffectScript.task = task;
    task->script = script;
    task->length = length;
    task->position = 0;
    task->timer = 0;
    task->onEnd = EffectScript_OnTaskEnd;
}

/* 0x021FF184 */
void EffectScript_Stop(void)
{
    Task_End(Task_GetById(sEffectScript.taskId));
}

/* 0x021FF1A0 task: runs commands until one of them waits for the next frame */
void EffectScript_Task(void)
{
    EffectScriptTask *task = Task_GetCurrent();

    if (task->length <= task->position) {
        EffectScript_Stop();
        return;
    }
    while (EffectScript_Step() == 0) {
    }
}

/* 0x021FF1D0 runs one command (EFFECT_CMD_) and answers 1 if the script goes on only with the next frame. Two errors of the original:
 * EFFECT_CMD_SCROLL_SUB keeps the new values but sets those of the main screen; EFFECT_CMD_RESET_SCROLL_SUB resets the main screen */
s32 EffectScript_Step(void)
{
    EffectScriptTask *task = Task_GetCurrent();
    s32 isMet;
    u32 distance;
    s32 skip;

    switch (task->script[task->position]) {
    case EFFECT_CMD_LOAD_MAIN:
        BgEffect_LoadMain((u16)task->script[task->position + 1],
                          (u16)task->script[task->position + 2],
                          (u16)task->script[task->position + 3]);
        task->position += 4;
        return 0;

    case EFFECT_CMD_LOAD_SUB:
        BgEffect_LoadSub((u16)task->script[task->position + 1],
                         (u16)task->script[task->position + 2],
                         (u16)task->script[task->position + 3]);
        task->position += 4;
        return 0;

    case EFFECT_CMD_UNLOAD_MAIN:
        BgEffect_UnloadMain((u16)task->script[task->position + 1]);
        task->position += 2;
        return 0;

    case EFFECT_CMD_UNLOAD_SUB:
        BgEffect_UnloadSub((u16)task->script[task->position + 1]);
        task->position += 2;
        return 0;

    case EFFECT_CMD_PLAY_MAIN:
        BgEffect_PlayMain((u16)task->script[task->position + 1],
                          (u16)task->script[task->position + 2],
                          (u16)task->script[task->position + 3],
                          (u16)task->script[task->position + 4],
                          (u16)task->script[task->position + 5],
                          (u16)task->script[task->position + 6]);
        task->position += 7;
        return 0;

    case EFFECT_CMD_PLAY_SUB:
        BgEffect_PlaySub((u16)task->script[task->position + 1],
                         (u16)task->script[task->position + 2],
                         (u16)task->script[task->position + 3],
                         (u16)task->script[task->position + 4],
                         (u16)task->script[task->position + 5],
                         (u16)task->script[task->position + 6]);
        task->position += 7;
        return 0;

    case EFFECT_CMD_SPRITE_MAIN:
        EffectSprite_CreateMain((u16)task->script[task->position + 1],
                                (u16)task->script[task->position + 2],
                                (u16)task->script[task->position + 3],
                                (u16)task->script[task->position + 4],
                                (u16)task->script[task->position + 5],
                                (u16)task->script[task->position + 6]);
        task->position += 7;
        return 0;

    case EFFECT_CMD_SPRITE_SUB:
        EffectSprite_CreateSub((u16)task->script[task->position + 1],
                               (u16)task->script[task->position + 2],
                               (u16)task->script[task->position + 3],
                               (u16)task->script[task->position + 4],
                               (u16)task->script[task->position + 5],
                               (u16)task->script[task->position + 6]);
        task->position += 7;
        return 0;

    case EFFECT_CMD_WAIT_MAIN:
        if (BgEffect_IsDoneMain(task->script[task->position + 1]) != 0) {
            task->position += 2;
        }
        return 1;

    case EFFECT_CMD_WAIT_SUB:
        if (BgEffect_IsDoneSub(task->script[task->position + 1]) != 0) {
            task->position += 2;
        }
        return 1;

    case EFFECT_CMD_WAIT_SPRITE:
        if (EffectSprite_IsDoneMain(task->script[task->position + 1]) != 0) {
            task->position += 2;
        }
        return 1;

    case EFFECT_CMD_WAIT:
        task->timer++;
        if (task->timer > task->script[task->position + 1]) {
            task->position += 2;
            task->timer = 0;
        }
        return 1;

    case EFFECT_CMD_SET_BRIGHTNESS:
        Palette_SetBrightnessMain(0, SPRITE_COLORS, task->script[task->position + 1]);
        Palette_MarkChangedMain();
        sEffectScript.brightness = task->script[task->position + 1];
        task->position += 2;
        return 1;

    case EFFECT_CMD_FADE:
        EffectScript_Fade(0, SPRITE_COLORS, task->script[task->position + 1]);
        task->position += 2;
        return 1;

    case EFFECT_CMD_WAIT_FADE:
        if (EffectScript_IsFadeDone() != 0) {
            task->position++;
        }
        return 1;

    case EFFECT_CMD_MUSIC:
        Sound_PlayMusic(task->script[task->position + 1]);
        task->position += 2;
        return 0;

    case EFFECT_CMD_STOP_MUSIC:
        Sound_StopMusic();
        task->position++;
        return 0;

    case EFFECT_CMD_SOUND:
        Sound_PlayEffect(task->script[task->position + 1]);
        task->position += 2;
        return 0;

    case EFFECT_CMD_STOP_SOUND:
        Sound_StopEffect();
        task->position++;
        return 0;

    case EFFECT_CMD_USE_OFFSET:
        BgEffect_UseOffset();
        task->position++;
        return 0;

    case EFFECT_CMD_IGNORE_OFFSET:
        BgEffect_IgnoreOffset();
        task->position++;
        return 0;

    case EFFECT_CMD_SCROLL_MAIN:
        sEffectScript.scrollXMain = task->script[task->position + 1];
        sEffectScript.scrollYMain = task->script[task->position + 2];
        Background_SetScrollMain(0, sEffectScript.scrollXMain, sEffectScript.scrollYMain);
        task->position += 3;
        return 1;

    case EFFECT_CMD_SCROLL_SUB:
        sEffectScript.scrollXSub = task->script[task->position + 1];
        sEffectScript.scrollYSub = task->script[task->position + 2];
        Background_SetScrollSub(0, sEffectScript.scrollXMain, sEffectScript.scrollYMain);
        task->position += 3;
        return 1;

    case EFFECT_CMD_SCROLL_BY_MAIN:
        sEffectScript.scrollXMain -= task->script[task->position + 1];
        sEffectScript.scrollYMain -= task->script[task->position + 2];
        Background_SetScrollMain(0, sEffectScript.scrollXMain, sEffectScript.scrollYMain);
        task->position += 3;
        return 1;

    case EFFECT_CMD_SCROLL_BY_SUB:
        sEffectScript.scrollXSub -= task->script[task->position + 1];
        sEffectScript.scrollYSub -= task->script[task->position + 2];
        Background_SetScrollSub(0, sEffectScript.scrollXSub, sEffectScript.scrollYSub);
        task->position += 3;
        return 1;

    case EFFECT_CMD_RESET_SCROLL_MAIN:
        sEffectScript.scrollXMain = 0;
        sEffectScript.scrollYMain = 0;
        Background_SetScrollMain(0, 0, 0);
        task->position++;
        return 0;

    case EFFECT_CMD_RESET_SCROLL_SUB:
        sEffectScript.scrollXSub = 0;
        sEffectScript.scrollYSub = 0;
        Background_SetScrollMain(0, 0, 0);
        task->position++;
        return 0;

    case EFFECT_CMD_END:
        task->timer++;
        if (task->timer > 1) {
            BgEffect_UseOffset();
            task->timer = 0;
            task->position++;
            EffectScript_Stop();
        }
        return 1;

    case EFFECT_CMD_JUMP:
        distance = task->script[task->position + 1] | (task->script[task->position + 2] << 16);
        task->position += distance / 2 + 1;
        return 0;

    case EFFECT_CMD_NOTHING:
        task->position++;
        return 0;

    case EFFECT_CMD_IF_FLAG:
        if ((u16)task->script[task->position + 2] != 0) {
            isMet = Flag_Test(task->script[task->position + 1]) != 0;
        } else if (Flag_Test(task->script[task->position + 1]) != 0) {
            isMet = 0;
        } else {
            isMet = 1;
        }
        if (isMet != 0) {
            skip = 5;
        } else {
            distance = task->script[task->position + 3] | (task->script[task->position + 4] << 16);
            skip = distance / 2 + 3;
        }
        task->position += skip;
        return 0;

    default:
        return 0;
    }
}

/* 0x021FFA6C 1 if no script runs */
u8 EffectScript_IsDone(void)
{
    return sEffectScript.task == 0;
}

/* 0x021FFA8C starts a task that brings count colours of the main screen from the first one on to a brightness, 1 per frame. It gets
 * darker for a brightness below 0, else brighter, whatever it is now: a goal on the other side is reached at once */
void EffectScript_Fade(u16 first, u16 count, s32 brightness)
{
    EffectFadeTask *task;

    if (sEffectScript.fadeTask != 0) {
        return;
    }
    task = Task_Create(EffectScript_FadeTask, 0x123);
    sEffectScript.fadeTask = task;
    task->goal = brightness;
    task->first = first;
    task->count = count;
    task->step = (brightness < 0) ? -1 : 1;
    task->onEnd = EffectScript_OnFadeEnd;
}

/* 0x021FFAF8 that task */
void EffectScript_FadeTask(void)
{
    EffectFadeTask *task = Task_GetCurrent();
    s16 brightness;
    s16 goal;

    sEffectScript.brightness += task->step;
    goal = task->goal;
    brightness = sEffectScript.brightness;
    if ((brightness < goal && task->step < 0) || (brightness > goal && task->step > 0)) {
        sEffectScript.brightness = goal;
        Palette_SetBrightnessMain(task->first, task->count, goal);
        Palette_MarkChangedMain();
        Task_End(task);
        return;
    }
    Palette_SetBrightnessMain(task->first, task->count, brightness);
    Palette_MarkChangedMain();
}

/* 0x021FFB80 */
void EffectScript_OnFadeEnd(void)
{
    sEffectScript.fadeTask = 0;
}

/* 0x021FFB94 */
u8 EffectScript_IsFadeDone(void)
{
    return sEffectScript.fadeTask == 0;
}

/* 0x021FFBB4 */
void EffectSprite_Init(void)
{
    __builtin__clear(sEffectSpritesMain, sizeof(sEffectSpritesMain));
    __builtin__clear(sEffectSpritesSub, sizeof(sEffectSpritesSub));
    sEffectSpriteState.task = 0;
    sEffectSpriteState.unused = 0;
}

/* 0x021FFC28 */
void EffectSprite_Start(void)
{
    TaskHead *task;

    EffectSprite_Init();
    task = Task_Create(EffectSprite_Task, 0x123);
    sEffectSpriteState.task = task;
    task->onEnd = EffectSprite_OnTaskEnd;
}

/* 0x021FFC60 */
void EffectSprite_End(void)
{
    Task_End(sEffectSpriteState.task);
}

/* 0x021FFC78 shows a sprite until its animation is over. x, y: in pixels, moved by the offset of the background effects */
void EffectSprite_CreateMain(u16 image, u16 palette, s16 x, s16 y, u16 anim, u32 slot)
{
    EffectSprite *effectSprite;

    if (slot >= EFFECT_SPRITES) {
        return;
    }
    if (sEffectSpritesMain[slot].flags & EFFECT_IN_USE) {
        EffectSprite_DeleteMain(slot);
    }
    effectSprite = &sEffectSpritesMain[slot];
    effectSprite->sprite = Sprite_CreateMain(image, x, y, palette, 0);
    effectSprite->flags |= EFFECT_IN_USE;
    effectSprite->slot = slot;
    effectSprite->x = x;
    effectSprite->y = y;
    Sprite_RestartAnimMain(effectSprite->sprite, anim);
    Sprite_SetPosMain(effectSprite->sprite, effectSprite->x + (gBgEffectOffsetOff ? 0 : gBgEffectOffsetX * 8),
                      effectSprite->y + (gBgEffectOffsetOff ? 0 : gBgEffectOffsetY * 8));
}

/* 0x021FFD5C on the sub screen no task looks after the sprite: it stays */
void EffectSprite_CreateSub(u16 image, u16 palette, s16 x, s16 y, u16 anim, u32 slot)
{
    EffectSprite *effectSprite;

    if (slot >= EFFECT_SPRITES) {
        return;
    }
    if (sEffectSpritesSub[slot].flags & EFFECT_IN_USE) {
        EffectSprite_DeleteSub(slot);
    }
    effectSprite = &sEffectSpritesSub[slot];
    effectSprite->sprite = Sprite_CreateSub(image, x, y, palette, 0);
    effectSprite->flags |= EFFECT_IN_USE;
    effectSprite->slot = slot;
    effectSprite->x = x;
    effectSprite->y = y;
    Sprite_RestartAnimSub(effectSprite->sprite, anim);
    Sprite_SetPosSub(effectSprite->sprite, effectSprite->x + (gBgEffectOffsetOff ? 0 : gBgEffectOffsetX * 8),
                     effectSprite->y + (gBgEffectOffsetOff ? 0 : gBgEffectOffsetY * 8));
}

/* 0x021FFE40 */
void EffectSprite_DeleteMain(s32 slot)
{
    if (sEffectSpritesMain[slot].flags & EFFECT_IN_USE) {
        Sprite_DeleteMain(sEffectSpritesMain[slot].sprite);
        __builtin__clear(&sEffectSpritesMain[slot], sizeof(EffectSprite));
    }
}

/* 0x021FFEA0 */
void EffectSprite_DeleteSub(s32 slot)
{
    if (sEffectSpritesSub[slot].flags & EFFECT_IN_USE) {
        Sprite_DeleteSub(sEffectSpritesSub[slot].sprite);
        __builtin__clear(&sEffectSpritesSub[slot], sizeof(EffectSprite));
    }
}

/* 0x021FFF00 */
void EffectSprite_DeleteAllMain(void)
{
    s32 i;

    for (i = 0; i < EFFECT_SPRITES; i++) {
        EffectSprite_DeleteMain(i);
    }
}

/* 0x021FFF20 */
void EffectSprite_OnTaskEnd(void)
{
    EffectSprite_DeleteAllMain();
}

/* 0x021FFF2C task: moves the sprites of the main screen with the offset and deletes those whose animation is over */
void EffectSprite_Task(void)
{
    s32 i;
    EffectSprite *effectSprite = sEffectSpritesMain;

    for (i = 0; i < EFFECT_SPRITES; i++, effectSprite++) {
        if (effectSprite->flags & EFFECT_IN_USE) {
            if (effectSprite->flags & EFFECT_DELETE_LATER) {
                EffectSprite_DeleteMain(effectSprite->slot);
            } else if (Sprite_IsAnimDoneMain(effectSprite->sprite) != 0) {
                EffectSprite_DeleteMain(effectSprite->slot);
            } else {
                Sprite_SetPosMain(effectSprite->sprite, effectSprite->x + (gBgEffectOffsetOff ? 0 : gBgEffectOffsetX * 8),
                                  effectSprite->y + (gBgEffectOffsetOff ? 0 : gBgEffectOffsetY * 8));
            }
        }
    }
}

/* 0x021FFFE8 1 if the slot is empty or the animation of its sprite is over */
u8 EffectSprite_IsDoneMain(u32 slot)
{
    EffectSprite *effectSprite;

    if (slot >= EFFECT_SPRITES) {
        return 1;
    }
    effectSprite = &sEffectSpritesMain[slot];
    if ((effectSprite->flags & EFFECT_IN_USE) == 0) {
        return 1;
    }
    return Sprite_IsAnimDoneMain(effectSprite->sprite) != 0;
}
