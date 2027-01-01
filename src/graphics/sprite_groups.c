/* arm9 0x020CF2E0-0x020D142C, 66 functions: groups of sprites that a script moves, scales and animates, and the functions that choose
 * between the two screens.
 *   .data 0x0212EAAC-0x0212EB2C, .bss 0x021F7F80-0x021F8144
 * Whether the original file began here can not be known: as one file with farm_goods.c everything gives the same bytes as well. It is cut
 * here because SpriteGroup_StartTask is the first function that uses this file's variables. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/nitro_sdk.h"
#include "shared/sprites.h"

#define GROUPS 8
#define GROUP_VARIABLES 8
#define MOVE_MODES 8                    /* MOVE_AT_ONCE to MOVE_STEPS_OF_32 */
#define FULL_SIZE 100                   /* percent */

/* the object of Sprite_GetMain and Sprite_GetSub (Sprite in sprites.c), only what this file uses */
typedef struct Sprite {
    u8 pad0[2];
    s16 x;                  /* 0x02 */
    u8 pad4[2];
    s16 y;                  /* 0x06 */
    u8 pad8[0x12];
    u16 flags;              /* 0x1a: SPRITE_... */
    u8 pad1c[0x18];
    s16 rounds;             /* 0x34: of the animation, ANIM_FOREVER */
    u8 pad36[6];
    s16 scaleXFrac;         /* 0x3c: scale, 16.16, written in halves */
    s16 scaleXInt;
    s16 scaleYFrac;         /* 0x40 */
    s16 scaleYInt;
} Sprite;

/* one sprite of a group, 0x20 bytes. The modes are MOVE_... */
typedef struct SpriteTrack {
    s32 sprite;
    s16 xEnd;               /* 0x04 */
    s16 yEnd;
    s16 xMode;              /* 0x08 */
    s16 yMode;
    s16 xWait;              /* 0x0c: frames before the movement starts */
    s16 yWait;
    s16 scaleX;             /* 0x10: percent */
    s16 scaleY;
    s16 scaleXEnd;          /* 0x14 */
    s16 scaleYEnd;
    s16 scaleXMode;         /* 0x18 */
    s16 scaleYMode;
    s16 nextAnim;           /* 0x1c: animation to play when this one is over, -1 = none */
    s16 nextRounds;
} SpriteTrack;

/* 0x38 bytes */
typedef struct SpriteGroup {
    u8 used : 1;
    u8 screen : 1;          /* GROUP_SCREEN_MAIN, GROUP_SCREEN_SUB */
    u8 unused0 : 6;
    s16 *script;            /* 0x04 */
    SpriteTrack *tracks;    /* 0x08: count entries */
    s32 count;
    s32 vars[GROUP_VARIABLES];      /* 0x10: of the script */
    s32 unread30;           /* the commands set it, 0 = the sprite was so already or 1 = done; nobody reads it */
    u16 done;               /* 0x34: bit n = a branch of the block on level n has run */
    s16 level;              /* 0x36: of the script's blocks */
} SpriteGroup;

/* the task object */
typedef struct SpriteGroupTask {
    void (*update)(void);
    u8 pad4[0xc];
    void (*end)(void);      /* 0x10 */
    u8 pad14[8];
    SpriteGroup *groups;    /* 0x1c: GROUPS entries */
} SpriteGroupTask;

/* one command of the script */
typedef struct ScriptCommand {
    s32 size;               /* in halfwords */
    s16 *(*run)(SpriteGroup *group, s16 *op);       /* returns where the script goes on, 0 = it stops */
} ScriptCommand;

void SpriteGroup_InitTask(SpriteGroupTask *task);
void SpriteGroup_Task(void);
void SpriteGroup_End(void);
void SpriteGroup_Update(SpriteGroup *group);
s16 *SpriteScript_Next(s16 *op);
s16 *SpriteScript_FindLabel(s16 *op, s32 label);
s16 *SpriteScript_Nothing(SpriteGroup *group, s16 *op);
s16 *SpriteScript_Label(SpriteGroup *group, s16 *op);
s16 *SpriteScript_Stop(SpriteGroup *group, s16 *op);
s16 *SpriteScript_Show(SpriteGroup *group, s16 *op);
s16 *SpriteScript_MoveX(SpriteGroup *group, s16 *op);
s16 *SpriteScript_MoveY(SpriteGroup *group, s16 *op);
s16 *SpriteScript_ScaleX(SpriteGroup *group, s16 *op);
s16 *SpriteScript_ScaleY(SpriteGroup *group, s16 *op);
s16 *SpriteScript_End(SpriteGroup *group, s16 *op);
s16 *SpriteScript_If(SpriteGroup *group, s16 *op);
s16 *SpriteScript_Else(SpriteGroup *group, s16 *op);
s16 *SpriteScript_ElseIf(SpriteGroup *group, s16 *op);
s16 *SpriteScript_EndIf(SpriteGroup *group, s16 *op);
s16 *SpriteScript_GetAnim(SpriteGroup *group, s16 *op);
s16 *SpriteScript_SetAnim(SpriteGroup *group, s16 *op);
s16 *SpriteScript_SetOrder(SpriteGroup *group, s16 *op);
u8 Sprite_GetAnim(s32 main, s32 sprite);
void Sprite_AddFlags(s32 main, s32 sprite, u16 flags);
s32 Sprite_IsAnimDone(s32 main, s32 sprite);
s32 Sprite_HasPoint(s32 main, u16 sprite, s16 x, s16 y);

/* 0x0212EAAC by SPRITE_CMD_... */
static ScriptCommand sSpriteScriptCommands[16] = {
    { 1, SpriteScript_Nothing },
    { 2, SpriteScript_Label },
    { 1, SpriteScript_Stop },
    { 3, SpriteScript_Show },
    { 5, SpriteScript_MoveX },
    { 5, SpriteScript_MoveY },
    { 4, SpriteScript_ScaleX },
    { 4, SpriteScript_ScaleY },
    { 4, SpriteScript_If },
    { 1, SpriteScript_Else },
    { 4, SpriteScript_ElseIf },
    { 1, SpriteScript_EndIf },
    { 3, SpriteScript_GetAnim },
    { 6, SpriteScript_SetAnim },
    { 3, SpriteScript_SetOrder },
    { 1, SpriteScript_End },
};

/* Variables without a value are laid out in reverse order of definition. aligned(4) is needed for the machine code of
 * SpriteGroup_InitTask */
static SpriteGroup sSpriteGroups[GROUPS] __attribute__((aligned(4)));
/* 0x021F7F80 id of the task, 0 = none */
static s32 sSpriteGroupTask;

/* 0x020CF2E0 starts the task that moves the groups; without it there are none */
void SpriteGroup_StartTask(void)
{
    SpriteGroupTask *task = Task_Create(SpriteGroup_Task, 0x400);

    sSpriteGroupTask = Task_GetId(task);
    SpriteGroup_InitTask(task);
}

/* 0x020CF314 makes a group of sprites; its number or -1. table: SpriteEntry, one for each sprite; base: first palette, added to that of
 * each entry; screen: GROUP_SCREEN_SUB or GROUP_SCREEN_MAIN */
s32 SpriteGroup_Create(void *table, s32 count, s32 base, s32 screen)
{
    SpriteEntry *entries = table;
    SpriteGroupTask *task;
    SpriteGroup *group;
    SpriteTrack *tracks;
    s32 found;
    s32 i;
    s32 k;
    s32 sprite;

    if (sSpriteGroupTask == 0) {
        return -1;
    }
    if (entries == 0 || count <= 0) {
        return -1;
    }
    task = Task_GetById(sSpriteGroupTask);
    found = -1;
    for (i = 0; i < GROUPS && found == -1; i++) {
        if (task->groups[i].used == 0) {
            found = i;
        }
    }
    if (found == -1) {
        return -1;
    }
    group = &task->groups[found];
    group->used = 1;
    group->screen = screen != 0 ? 1 : 0;
    group->script = 0;
    group->count = count;
    group->tracks = 0;
    if (group->count > 0) {
        tracks = HeapAlloc(group->count * sizeof(SpriteTrack), 4);
        group->tracks = tracks;
        MI_CpuFill8(tracks, 0, group->count * sizeof(SpriteTrack));
    }
    for (k = 0; k < GROUP_VARIABLES; k++) {
        group->vars[k] = 0;
    }
    for (i = 0; i < count; i++) {
        if (group->screen == 1) {
            sprite = Sprite_CreateSub(entries[i].image, entries[i].x, entries[i].y, (u16)(base + entries[i].palette),
                entries[i].paletteRow);
            Sprite_SetOrderSub(sprite, entries[i].order);
            Sprite_SetPrioritySub(sprite, entries[i].priority);
            if (entries[i].anim >= 0) {
                Sprite_SetAnimSub(sprite, entries[i].anim, entries[i].rounds);
            }
        } else {
            sprite = Sprite_CreateMain(entries[i].image, entries[i].x, entries[i].y, base + entries[i].palette,
                entries[i].paletteRow);
            Sprite_SetOrderMain(sprite, entries[i].order);
            Sprite_SetPriorityMain(sprite, entries[i].priority);
            if (entries[i].anim >= 0) {
                Sprite_SetAnimMain(sprite, entries[i].anim, entries[i].rounds);
            }
        }
        group->tracks[i].sprite = sprite;
        group->tracks[i].xEnd = entries[i].x;
        group->tracks[i].yEnd = entries[i].y;
        group->tracks[i].xMode = MOVE_DONE;
        group->tracks[i].yMode = MOVE_DONE;
        group->tracks[i].xWait = 0;
        group->tracks[i].yWait = 0;
        group->tracks[i].scaleX = FULL_SIZE;
        group->tracks[i].scaleY = FULL_SIZE;
        group->tracks[i].scaleXEnd = FULL_SIZE;
        group->tracks[i].scaleYEnd = FULL_SIZE;
        group->tracks[i].scaleXMode = MOVE_DONE;
        group->tracks[i].scaleYMode = MOVE_DONE;
    }
    return found;
}

/* 0x020CF668 gives a group its script; 0 = there is no such group */
s32 SpriteGroup_SetScript(s32 idx, void *script)
{
    SpriteGroupTask *task;
    SpriteGroup *group;

    if (sSpriteGroupTask == 0) {
        return 0;
    }
    task = Task_GetById(sSpriteGroupTask);
    group = &task->groups[idx];
    if (group->used == 0) {
        return 0;
    }
    group->script = script;
    return 1;
}

/* 0x020CF6BC deletes a group and its sprites */
s32 SpriteGroup_Delete(s32 idx)
{
    SpriteGroupTask *task;
    SpriteGroup *group;
    s32 i;

    if (sSpriteGroupTask == 0) {
        return 0;
    }
    if (idx < 0 || idx >= GROUPS) {
        return 0;
    }
    task = Task_GetById(sSpriteGroupTask);
    group = &task->groups[idx];
    if (group->used == 0) {
        return 0;
    }
    for (i = 0; i < group->count; i++) {
        if (group->screen == 1) {
            Sprite_DeleteSub(group->tracks[i].sprite);
        } else {
            Sprite_DeleteMain(group->tracks[i].sprite);
        }
    }
    if (group->count > 0) {
        HeapFree(group->tracks);
        group->tracks = 0;
        group->count = 0;
    }
    group->used = 0;
    MI_CpuFill8(group, 0, sizeof(SpriteGroup));
    return 1;
}

/* 0x020CF7C0 runs the script from a label to the next SPRITE_CMD_STOP, all in one frame. The movements that it starts go on by
 * themselves. */
s32 SpriteGroup_RunLabel(s32 idx, s32 label)
{
    SpriteGroupTask *task;
    SpriteGroup *group;
    s16 *op;
    s16 *(*run)(SpriteGroup *group, s16 *op);

    if (sSpriteGroupTask == 0) {
        return 0;
    }
    if (idx < 0 || idx >= GROUPS) {
        return 0;
    }
    task = Task_GetById(sSpriteGroupTask);
    group = &task->groups[idx];
    if (group->used == 0) {
        return 0;
    }
    op = SpriteScript_FindLabel(group->script, label);
    if (op == 0) {
        return 0;
    }
    group->done = 0;
    group->level = 0;
    while (op != 0) {
        run = sSpriteScriptCommands[*op].run;
        if (run == 0) {
            op = 0;
        } else {
            op = run(group, op);
        }
    }
    return 1;
}

/* 0x020CF88C sets a variable of the script */
s32 SpriteGroup_SetVar(s32 idx, s32 variable, s32 value)
{
    SpriteGroupTask *task;
    SpriteGroup *group;

    if (sSpriteGroupTask == 0) {
        return 0;
    }
    if (idx < 0 || idx >= GROUPS) {
        return 0;
    }
    task = Task_GetById(sSpriteGroupTask);
    group = &task->groups[idx];
    if (group->used == 0) {
        return 0;
    }
    if (variable < 0 || variable >= GROUP_VARIABLES) {
        return 0;
    }
    group->vars[variable] = value;
    return 1;
}

/* 0x020CF91C number of a sprite of the group for the Sprite_ functions, or -1 */
s32 SpriteGroup_GetSprite(s32 idx, s32 track)
{
    SpriteGroupTask *task;
    SpriteGroup *group;

    if (sSpriteGroupTask == 0) {
        return -1;
    }
    if (idx < 0 || idx >= GROUPS) {
        return -1;
    }
    task = Task_GetById(sSpriteGroupTask);
    group = &task->groups[idx];
    if (group->used == 0) {
        return -1;
    }
    if (track < 0 || track >= group->count) {
        return -1;
    }
    return group->tracks[track].sprite;
}

/* 0x020CF9A8 is something still going on? track < 0: with any sprite. what: GROUP_BUSY_... */
s32 SpriteGroup_IsBusy(s32 idx, s32 track, u32 what)
{
    s32 busy = 0;
    SpriteGroupTask *task;
    SpriteGroup *group;
    s32 end;
    Sprite *sprite;

    if (sSpriteGroupTask == 0) {
        return busy;
    }
    if (idx < 0 || idx >= GROUPS) {
        return 0;
    }
    task = Task_GetById(sSpriteGroupTask);
    group = &task->groups[idx];
    if (track < 0) {
        end = group->count;
        track = 0;
    } else {
        end = track + 1;
    }
    for (; track < end; track++) {
        if (what & GROUP_BUSY_HIDDEN) {
            if (group->screen == 1) {
                sprite = Sprite_GetSub(group->tracks[track].sprite);
            } else {
                sprite = Sprite_GetMain(group->tracks[track].sprite);
            }
            if (sprite->flags & SPRITE_HIDDEN) {
                busy = 1;
                break;
            }
        }
        if ((what & GROUP_BUSY_X) && group->tracks[track].xMode != MOVE_DONE) {
            busy = 1;
            break;
        }
        if ((what & GROUP_BUSY_Y) && group->tracks[track].yMode != MOVE_DONE) {
            busy = 1;
            break;
        }
        if (what & GROUP_BUSY_ANIM) {
            if (Sprite_IsAnimDone(group->screen == 1 ? 0 : 1, group->tracks[track].sprite) != 0) {
                busy = 1;
                break;
            }
            sprite = Sprite_Get(group->screen == 1 ? 0 : 1, group->tracks[track].sprite);
            if (sprite->rounds < 0) {
                busy = 1;
                break;
            }
        }
    }
    return busy;
}

/* 0x020CFB40 the sprite of the group that the point x, y lies on, for the pen: -1 = none, also when the group is not on the lower screen
 * (the question is whether the other screen is the upper one). track < 0: any sprite */
s32 SpriteGroup_FindAt(s32 idx, s32 track, s32 x, s32 y)
{
    SpriteGroupTask *task;
    SpriteGroup *group;
    s32 end;

    if (sSpriteGroupTask == 0) {
        return 0;
    }
    if (idx < 0 || idx >= GROUPS) {
        return 0;
    }
    task = Task_GetById(sSpriteGroupTask);
    group = &task->groups[idx];
    if (Screen_IsUpper(group->screen == 1) == 0) {
        return -1;
    }
    if (track < 0) {
        end = group->count;
        track = 0;
    } else {
        end = track + 1;
    }
    for (; track < end; track++) {
        if (Sprite_HasPoint(group->screen != 1, group->tracks[track].sprite, x, y) != 0) {
            return track;
        }
    }
    return -1;
}

/* 0x020CFC44 plays an animation. The original tests idx > 8 here and in the next four functions, so 8 passes */
void SpriteGroup_SetAnim(s32 idx, s32 track, s32 anim, s32 rounds)
{
    SpriteGroupTask *task = Task_GetById(sSpriteGroupTask);
    SpriteGroup *group;

    if (idx < 0 || idx > GROUPS) {
        return;
    }
    group = &task->groups[idx];
    if (group->used == 0) {
        return;
    }
    if (track < 0 || track >= group->count) {
        return;
    }
    if (group->tracks[track].sprite < 0) {
        return;
    }
    Sprite_SetAnim(group->screen != 1, group->tracks[track].sprite, anim, rounds);
    group->tracks[track].nextAnim = -1;
    group->tracks[track].nextRounds = -1;
}

/* 0x020CFD04 shows a sprite of the group */
void SpriteGroup_Show(s32 idx, s32 track)
{
    SpriteGroupTask *task = Task_GetById(sSpriteGroupTask);
    SpriteGroup *group;

    if (idx < 0 || idx > GROUPS) {
        return;
    }
    group = &task->groups[idx];
    if (group->used == 0) {
        return;
    }
    if (track < 0 || track >= group->count) {
        return;
    }
    if (group->tracks[track].sprite < 0) {
        return;
    }
    Sprite_ClearFlags(group->screen != 1, group->tracks[track].sprite, SPRITE_HIDDEN);
}

/* 0x020CFD94 hides one */
void SpriteGroup_Hide(s32 idx, s32 track)
{
    SpriteGroupTask *task = Task_GetById(sSpriteGroupTask);
    SpriteGroup *group;

    if (idx < 0 || idx > GROUPS) {
        return;
    }
    group = &task->groups[idx];
    if (group->used == 0) {
        return;
    }
    if (track < 0 || track >= group->count) {
        return;
    }
    if (group->tracks[track].sprite < 0) {
        return;
    }
    Sprite_SetFlags(group->screen != 1, group->tracks[track].sprite, SPRITE_HIDDEN);
}

/* 0x020CFE24 lets one move to x. mode: MOVE_... */
void SpriteGroup_MoveX(s32 idx, s32 track, s32 x, s32 mode)
{
    SpriteGroupTask *task = Task_GetById(sSpriteGroupTask);
    SpriteGroup *group;

    if (idx < 0 || idx > GROUPS) {
        return;
    }
    group = &task->groups[idx];
    if (group->used == 0) {
        return;
    }
    if (track < 0 || track >= group->count) {
        return;
    }
    if (group->tracks[track].sprite < 0) {
        return;
    }
    group->tracks[track].xEnd = x;
    group->tracks[track].xMode = mode;
    group->tracks[track].xWait = 0;
}

/* 0x020CFEC4 lets one move to y */
void SpriteGroup_MoveY(s32 idx, s32 track, s32 y, s32 mode)
{
    SpriteGroupTask *task = Task_GetById(sSpriteGroupTask);
    SpriteGroup *group;

    if (idx < 0 || idx > GROUPS) {
        return;
    }
    group = &task->groups[idx];
    if (group->used == 0) {
        return;
    }
    if (track < 0 || track >= group->count) {
        return;
    }
    if (group->tracks[track].sprite < 0) {
        return;
    }
    group->tracks[track].yEnd = y;
    group->tracks[track].yMode = mode;
    group->tracks[track].yWait = 0;
}

/* 0x020CFF64 */
void SpriteGroup_InitTask(SpriteGroupTask *task)
{
    s32 i;

    task->groups = sSpriteGroups;
    for (i = 0; i < GROUPS; i++) {
        MI_CpuFill8(&task->groups[i], 0, sizeof(SpriteGroup));
    }
    task->end = SpriteGroup_End;
    task->update = SpriteGroup_Task;
}

/* 0x020CFFC8 */
void SpriteGroup_Task(void)
{
    s32 i;
    SpriteGroupTask *task = Task_GetCurrent();

    for (i = 0; i < GROUPS; i++) {
        SpriteGroup_Update(&task->groups[i]);
    }
}

/* 0x020CFFFC */
void SpriteGroup_End(void)
{
    s32 i;
    SpriteGroupTask *task = Task_GetCurrent();

    for (i = 0; i < GROUPS; i++) {
        MI_CpuFill8(&task->groups[i], 0, sizeof(SpriteGroup));
    }
}

static inline Sprite *GetTrackSprite(SpriteGroup *group, const long i)
{
    return group->screen == 1 ? Sprite_GetSub(group->tracks[i].sprite) : Sprite_GetMain(group->tracks[i].sprite);
}

static inline BOOL IsWaitingX(SpriteGroup *group, const long i)
{
    return group->tracks[i].xWait > 0;
}

static inline BOOL IsWaitingY(SpriteGroup *group, const long i)
{
    return group->tracks[i].yWait > 0;
}

/* 0x020D0040 one frame of a group. In the four switches each MOVE_STEPS_OF_ case adds its part to step and falls through to the next. step
 * is not set back to 0 between the four values: the original does the same */
void SpriteGroup_Update(SpriteGroup *group)
{
    long step;
    Sprite *sprite;
    long i;

    if (!group->used) {
        return;
    }
    for (i = 0; i < group->count; i++) {
        sprite = GetTrackSprite(group, i);
        if (group->tracks[i].nextAnim >= 0 && Sprite_IsAnimDone(group->screen == 1 ? 0 : 1, group->tracks[i].sprite) == 1) {
            Sprite_SetAnim(group->screen == 1 ? 0 : 1, group->tracks[i].sprite, group->tracks[i].nextAnim,
                group->tracks[i].nextRounds);
            group->tracks[i].nextAnim = -1;
            group->tracks[i].nextRounds = -1;
        }
        step = 0;

        if (group->tracks[i].xMode >= 0 && group->tracks[i].xMode < MOVE_MODES) {
            if (IsWaitingX(group, i)) {
                group->tracks[i].xWait--;
            } else {
                long x = sprite->x;

                group->tracks[i].xWait = 0;
                switch (group->tracks[i].xMode) {
                case MOVE_HALFWAY:
                    x = (s16)((sprite->x + group->tracks[i].xEnd) / 2);
                    break;
                case MOVE_AT_ONCE:
                    x = group->tracks[i].xEnd;
                    break;
                case MOVE_STEPS_OF_32:
                    step += 16;
                case MOVE_STEPS_OF_16:
                    step += 8;
                case MOVE_STEPS_OF_8:
                    step += 4;
                case MOVE_STEPS_OF_4:
                    step += 2;
                case MOVE_STEPS_OF_2:
                    step += 1;
                case MOVE_STEPS_OF_1:
                    step += 1;
                    x = group->tracks[i].xEnd;
                    if (group->tracks[i].xEnd - sprite->x > 0) {
                        if (group->tracks[i].xEnd - sprite->x > step) {
                            x = sprite->x + step;
                        }
                    } else {
                        if (-(group->tracks[i].xEnd - sprite->x) > step) {
                            x = sprite->x - step;
                        }
                    }
                    break;
                }
                sprite->x = x;
                if (Value_IsNear(sprite->x, group->tracks[i].xEnd)) {
                    sprite->x = group->tracks[i].xEnd;
                    group->tracks[i].xMode = MOVE_DONE;
                }
            }
        }

        if (group->tracks[i].yMode >= 0 && group->tracks[i].yMode < MOVE_MODES) {
            if (IsWaitingY(group, i)) {
                group->tracks[i].yWait--;
            } else {
                long y = sprite->y;

                group->tracks[i].yWait = 0;
                switch (group->tracks[i].yMode) {
                case MOVE_HALFWAY:
                    y = (s16)((sprite->y + group->tracks[i].yEnd) / 2);
                    break;
                case MOVE_AT_ONCE:
                    y = group->tracks[i].yEnd;
                    break;
                case MOVE_STEPS_OF_32:
                    step += 16;
                case MOVE_STEPS_OF_16:
                    step += 8;
                case MOVE_STEPS_OF_8:
                    step += 4;
                case MOVE_STEPS_OF_4:
                    step += 2;
                case MOVE_STEPS_OF_2:
                    step += 1;
                case MOVE_STEPS_OF_1:
                    step += 1;
                    y = group->tracks[i].yEnd;
                    if (group->tracks[i].yEnd - sprite->y > 0) {
                        if (group->tracks[i].yEnd - sprite->y > step) {
                            y = sprite->y + step;
                        }
                    } else {
                        if (-(group->tracks[i].yEnd - sprite->y) > step) {
                            y = sprite->y - step;
                        }
                    }
                    break;
                }
                sprite->y = y;
                if (Value_IsNear(sprite->y, group->tracks[i].yEnd)) {
                    sprite->y = group->tracks[i].yEnd;
                    group->tracks[i].yMode = MOVE_DONE;
                }
            }
        }

        if (group->tracks[i].scaleXMode >= 0 && group->tracks[i].scaleXMode < MOVE_MODES) {
            long scaleX = group->tracks[i].scaleX;

            switch (group->tracks[i].scaleXMode) {
            case MOVE_HALFWAY:
                scaleX = (group->tracks[i].scaleX + group->tracks[i].scaleXEnd) / 2;
                break;
            case MOVE_AT_ONCE:
                scaleX = group->tracks[i].scaleXEnd;
                break;
            case MOVE_STEPS_OF_32:
                step += 16;
            case MOVE_STEPS_OF_16:
                step += 8;
            case MOVE_STEPS_OF_8:
                step += 4;
            case MOVE_STEPS_OF_4:
                step += 2;
            case MOVE_STEPS_OF_2:
                step += 1;
            case MOVE_STEPS_OF_1:
                step += 1;
                scaleX = group->tracks[i].scaleXEnd;
                if (group->tracks[i].scaleXEnd - group->tracks[i].scaleX > 0) {
                    if (group->tracks[i].scaleXEnd - group->tracks[i].scaleX > step) {
                        scaleX = step + group->tracks[i].scaleX;
                    }
                } else {
                    if (-(group->tracks[i].scaleXEnd - group->tracks[i].scaleX) > step) {
                        scaleX = group->tracks[i].scaleX - step;
                    }
                }
                break;
            }
            group->tracks[i].scaleX = scaleX;
            if (scaleX == FULL_SIZE) {
                sprite->scaleXInt = 1;
                sprite->scaleXFrac = 0;
            } else if (scaleX == 0) {
                sprite->scaleXInt = 0;
                sprite->scaleXFrac = 0;
            } else {
                sprite->scaleXInt = scaleX / FULL_SIZE;
                sprite->scaleXFrac = ((scaleX % FULL_SIZE) << 16) / FULL_SIZE;
            }
            /* error of the original: scaleXEnd and scaleXMode are meant */
            if (group->tracks[i].scaleX == group->tracks[i].xEnd) {
                group->tracks[i].xMode = MOVE_DONE;
            }
        }

        if (group->tracks[i].scaleYMode >= 0 && group->tracks[i].scaleYMode < MOVE_MODES) {
            long scaleY = group->tracks[i].scaleY;

            switch (group->tracks[i].scaleYMode) {
            case MOVE_HALFWAY:
                scaleY = (group->tracks[i].scaleY + group->tracks[i].scaleYEnd) / 2;
                break;
            case MOVE_AT_ONCE:
                scaleY = group->tracks[i].scaleYEnd;
                break;
            case MOVE_STEPS_OF_32:
                step += 16;
            case MOVE_STEPS_OF_16:
                step += 8;
            case MOVE_STEPS_OF_8:
                step += 4;
            case MOVE_STEPS_OF_4:
                step += 2;
            case MOVE_STEPS_OF_2:
                step += 1;
            case MOVE_STEPS_OF_1:
                step += 1;
                scaleY = group->tracks[i].scaleYEnd;
                if (group->tracks[i].scaleYEnd - group->tracks[i].scaleY > 0) {
                    if (group->tracks[i].scaleYEnd - group->tracks[i].scaleY > step) {
                        scaleY = step + group->tracks[i].scaleY;
                    }
                } else {
                    if (-(group->tracks[i].scaleYEnd - group->tracks[i].scaleY) > step) {
                        scaleY = group->tracks[i].scaleY - step;
                    }
                }
                break;
            }
            group->tracks[i].scaleY = scaleY;
            if (scaleY == FULL_SIZE) {
                sprite->scaleYInt = 1;
                sprite->scaleYFrac = 0;
            } else if (scaleY == 0) {
                sprite->scaleYInt = 0;
                sprite->scaleYFrac = 0;
            } else {
                sprite->scaleYInt = scaleY / FULL_SIZE;
                sprite->scaleYFrac = ((scaleY % FULL_SIZE) << 16) / FULL_SIZE;
            }
            /* the same error */
            if (group->tracks[i].scaleY == group->tracks[i].yEnd) {
                group->tracks[i].yMode = MOVE_DONE;
            }
        }
    }
}

/* 0x020D05F8 the next command */
s16 *SpriteScript_Next(s16 *op)
{
    return op + sSpriteScriptCommands[*op].size;
}

/* 0x020D0610 looks for a label; 0 = the script has none with this number */
s16 *SpriteScript_FindLabel(s16 *op, s32 label)
{
    if (op == 0) {
        return 0;
    }
    for (;;) {
        if (op[0] == SPRITE_CMD_LABEL && label == op[1]) {
            return op;
        }
        op = SpriteScript_Next(op);
        if (op[0] == SPRITE_CMD_END) {
            return 0;
        }
    }
}

/* 0x020D0650 SPRITE_CMD_NOTHING */
s16 *SpriteScript_Nothing(SpriteGroup *group, s16 *op)
{
    group->unread30 = 1;
    return SpriteScript_Next(op);
}

/* 0x020D0668 SPRITE_CMD_LABEL */
s16 *SpriteScript_Label(SpriteGroup *group, s16 *op)
{
    group->unread30 = 1;
    return SpriteScript_Next(op);
}

/* 0x020D0680 SPRITE_CMD_STOP */
s16 *SpriteScript_Stop(SpriteGroup *group, s16 *op)
{
    group->unread30 = 1;
    return 0;
}

/* 0x020D0690 SPRITE_CMD_SHOW. op[1] sprite, -1 = all; op[2] 0 = hide, else show */
s16 *SpriteScript_Show(SpriteGroup *group, s16 *op)
{
    s32 start;
    s32 end;
    s32 i;
    s32 show;
    Sprite *sprite;

    show = (op[2] != 0);
    start = op[1];
    if (start < 0) {
        start = 0;
        end = group->count;
    } else {
        end = start + 1;
    }
    group->unread30 = 1;
    for (i = start; i < end; i++) {
        sprite = Sprite_Get(group->screen != 1, group->tracks[i].sprite);
        if (show == 0) {
            if (sprite->flags & SPRITE_HIDDEN) {
                group->unread30 = 0;
            }
            Sprite_AddFlags(group->screen != 1, group->tracks[i].sprite, SPRITE_HIDDEN);
        } else {
            if (!(sprite->flags & SPRITE_HIDDEN)) {
                group->unread30 = 0;
            }
            Sprite_ClearFlags(group->screen != 1, group->tracks[i].sprite, SPRITE_HIDDEN);
        }
    }
    return SpriteScript_Next(op);
}

/* 0x020D078C SPRITE_CMD_MOVE_X. op[1] sprite, op[2] end, op[3] MOVE_..., op[4] frames to wait */
s16 *SpriteScript_MoveX(SpriteGroup *group, s16 *op)
{
    s32 i;
    s16 end;
    s16 mode;
    s16 wait;

    i = op[1];
    wait = op[4];
    end = op[2];
    mode = op[3];
    if (wait < 0) {
        wait = 0;
    }
    group->tracks[i].xEnd = end;
    group->tracks[i].xMode = mode;
    group->tracks[i].xWait = wait;
    group->unread30 = 1;
    return SpriteScript_Next(op);
}

/* 0x020D07E0 SPRITE_CMD_MOVE_Y, the same */
s16 *SpriteScript_MoveY(SpriteGroup *group, s16 *op)
{
    s32 i;
    s16 end;
    s16 mode;
    s16 wait;

    i = op[1];
    wait = op[4];
    end = op[2];
    mode = op[3];
    if (wait < 0) {
        wait = 0;
    }
    group->tracks[i].yEnd = end;
    group->tracks[i].yMode = mode;
    group->tracks[i].yWait = wait;
    group->unread30 = 1;
    return SpriteScript_Next(op);
}

/* 0x020D0834 SPRITE_CMD_SCALE_X. op[1] sprite, op[2] percent, op[3] MOVE_... */
s16 *SpriteScript_ScaleX(SpriteGroup *group, s16 *op)
{
    s16 i = op[1];
    s16 end = op[2];
    s16 mode = op[3];

    group->tracks[i].scaleXEnd = end;
    group->tracks[i].scaleXMode = mode;
    group->unread30 = 1;
    return SpriteScript_Next(op);
}

/* 0x020D0870 SPRITE_CMD_SCALE_Y, the same */
s16 *SpriteScript_ScaleY(SpriteGroup *group, s16 *op)
{
    s16 i = op[1];
    s16 end = op[2];
    s16 mode = op[3];

    group->tracks[i].scaleYEnd = end;
    group->tracks[i].scaleYMode = mode;
    group->unread30 = 1;
    return SpriteScript_Next(op);
}

/* 0x020D08AC SPRITE_CMD_END */
s16 *SpriteScript_End(SpriteGroup *group, s16 *op)
{
    return 0;
}

/* 0x020D08B4 SPRITE_CMD_IF. op[1] SPRITE_IF_..., op[2] variable, op[3] value. When the condition does not hold it goes on to the else,
 * else if or end if of the same level. With another comparison than 0 to 5 the original uses `ok` unset */
s16 *SpriteScript_If(SpriteGroup *group, s16 *op)
{
    u32 ok;
    u32 searching;
    s16 level;
    s32 value;
    s32 variable;
    s32 kind;

    kind = op[1];
    variable = op[2];
    value = op[3];
    group->level++;
    switch (kind) {
    case SPRITE_IF_EQUAL:
        ok = value == group->vars[variable];
        break;
    case SPRITE_IF_NOT_EQUAL:
        ok = value != group->vars[variable];
        break;
    case SPRITE_IF_NOT_ABOVE:
        ok = group->vars[variable] <= value;
        break;
    case SPRITE_IF_BELOW:
        ok = group->vars[variable] < value;
        break;
    case SPRITE_IF_NOT_BELOW:
        ok = group->vars[variable] >= value;
        break;
    case SPRITE_IF_ABOVE:
        ok = group->vars[variable] > value;
        break;
    }
    if (ok == 1) {
        group->done |= 1 << group->level;
        group->unread30 = 1;
        return SpriteScript_Next(op);
    }
    level = group->level;
    searching = 1;
    do {
        op = SpriteScript_Next(op);
        switch (op[0]) {
        case SPRITE_CMD_NOTHING:
        case SPRITE_CMD_LABEL:
        case SPRITE_CMD_STOP:
        case SPRITE_CMD_SHOW:
        case SPRITE_CMD_MOVE_X:
        case SPRITE_CMD_MOVE_Y:
        case SPRITE_CMD_SCALE_X:
        case SPRITE_CMD_SCALE_Y:
            break;
        case SPRITE_CMD_IF:
            group->level++;
            break;
        case SPRITE_CMD_ELSE:
        case SPRITE_CMD_ELSE_IF:
            if (group->level < level) {
                searching = 0;
            } else if (group->level == level) {
                searching = 0;
            }
            break;
        case SPRITE_CMD_END_IF:
            if (group->level == level) {
                searching = 0;
            } else {
                group->level--;
            }
            break;
        case SPRITE_CMD_GET_ANIM:
        case SPRITE_CMD_SET_ANIM:
        case SPRITE_CMD_SET_ORDER:
        case SPRITE_CMD_END:
            break;
        }
    } while (searching != 0);
    group->unread30 = 1;
    return op;
}

/* 0x020D0A74 SPRITE_CMD_ELSE: runs the branch if no other one of this block has run, else goes on to the end if */
s16 *SpriteScript_Else(SpriteGroup *group, s16 *op)
{
    s32 searching;
    s32 level;

    level = group->level;
    searching = 1;
    if ((group->done & (1 << level)) == 0) {
        group->done |= 1 << level;
        group->unread30 = 1;
        return SpriteScript_Next(op);
    }
    do {
        op = SpriteScript_Next(op);
        switch ((u32)op[0]) {
        case SPRITE_CMD_NOTHING:
        case SPRITE_CMD_LABEL:
        case SPRITE_CMD_STOP:
        case SPRITE_CMD_SHOW:
        case SPRITE_CMD_MOVE_X:
        case SPRITE_CMD_MOVE_Y:
        case SPRITE_CMD_SCALE_X:
        case SPRITE_CMD_SCALE_Y:
        case SPRITE_CMD_GET_ANIM:
        case SPRITE_CMD_SET_ANIM:
        case SPRITE_CMD_SET_ORDER:
        case SPRITE_CMD_END:
            break;
        case SPRITE_CMD_IF:
            group->level++;
            break;
        case SPRITE_CMD_ELSE:
        case SPRITE_CMD_ELSE_IF:
            if (group->level < level) {
                searching = 0;
            }
            break;
        case SPRITE_CMD_END_IF:
            if (group->level == level) {
                searching = 0;
            } else {
                group->level--;
            }
            break;
        }
    } while (searching != 0);
    group->unread30 = 1;
    return op;
}

/* 0x020D0B58 SPRITE_CMD_ELSE_IF: both of the two before in one; `ok` can be unset as in SpriteScript_If */
s16 *SpriteScript_ElseIf(SpriteGroup *group, s16 *op)
{
    u32 ok;
    u32 searchingEnd;
    u32 searching;
    s16 level;
    s32 value;
    s32 variable;
    s32 kind;

    level = group->level;
    searchingEnd = 1;
    kind = op[1];
    variable = op[2];
    value = op[3];
    if ((group->done & (1 << level)) == 0) {
        switch (kind) {
        case SPRITE_IF_EQUAL:
            ok = value == group->vars[variable];
            break;
        case SPRITE_IF_NOT_EQUAL:
            ok = value != group->vars[variable];
            break;
        case SPRITE_IF_NOT_ABOVE:
            ok = group->vars[variable] <= value;
            break;
        case SPRITE_IF_BELOW:
            ok = group->vars[variable] < value;
            break;
        case SPRITE_IF_NOT_BELOW:
            ok = group->vars[variable] >= value;
            break;
        case SPRITE_IF_ABOVE:
            ok = group->vars[variable] > value;
            break;
        }
        if (ok == 1) {
            group->done |= (1 << level);
            group->unread30 = 1;
            return SpriteScript_Next(op);
        }
        searching = 1;
        do {
            op = SpriteScript_Next(op);
            switch (op[0]) {
            case SPRITE_CMD_IF:
                group->level++;
                break;
            case SPRITE_CMD_ELSE:
            case SPRITE_CMD_ELSE_IF:
                if (group->level < level) {
                    searching = 0;
                } else if (group->level == level) {
                    searching = 0;
                }
                break;
            case SPRITE_CMD_END_IF:
                if (group->level == level) {
                    searching = 0;
                } else {
                    group->level--;
                }
                break;
            case SPRITE_CMD_NOTHING:
            case SPRITE_CMD_LABEL:
            case SPRITE_CMD_STOP:
            case SPRITE_CMD_SHOW:
            case SPRITE_CMD_MOVE_X:
            case SPRITE_CMD_MOVE_Y:
            case SPRITE_CMD_SCALE_X:
            case SPRITE_CMD_SCALE_Y:
            case SPRITE_CMD_GET_ANIM:
            case SPRITE_CMD_SET_ANIM:
            case SPRITE_CMD_SET_ORDER:
            case SPRITE_CMD_END:
                break;
            }
        } while (searching != 0);
        group->unread30 = 1;
        return op;
    }
    do {
        op = SpriteScript_Next(op);
        switch (op[0]) {
        case SPRITE_CMD_IF:
            group->level++;
            break;
        case SPRITE_CMD_ELSE:
        case SPRITE_CMD_ELSE_IF:
            if (group->level < level) {
                searchingEnd = 0;
            }
            break;
        case SPRITE_CMD_END_IF:
            if (group->level == level) {
                searchingEnd = 0;
            } else {
                group->level--;
            }
            break;
        case SPRITE_CMD_NOTHING:
        case SPRITE_CMD_LABEL:
        case SPRITE_CMD_STOP:
        case SPRITE_CMD_SHOW:
        case SPRITE_CMD_MOVE_X:
        case SPRITE_CMD_MOVE_Y:
        case SPRITE_CMD_SCALE_X:
        case SPRITE_CMD_SCALE_Y:
        case SPRITE_CMD_GET_ANIM:
        case SPRITE_CMD_SET_ANIM:
        case SPRITE_CMD_SET_ORDER:
        case SPRITE_CMD_END:
            break;
        }
    } while (searchingEnd != 0);
    group->unread30 = 1;
    return op;
}

/* 0x020D0DCC SPRITE_CMD_END_IF */
s16 *SpriteScript_EndIf(SpriteGroup *group, s16 *op)
{
    group->done &= ~(1 << group->level);
    group->level--;
    group->unread30 = 1;
    return SpriteScript_Next(op);
}

/* 0x020D0E04 SPRITE_CMD_GET_ANIM. op[1] variable, op[2] sprite: the number of its animation goes into the variable */
s16 *SpriteScript_GetAnim(SpriteGroup *group, s16 *op)
{
    s32 variable = op[1];

    group->vars[variable] = Sprite_GetAnim(group->screen != 1, group->tracks[op[2]].sprite);
    group->unread30 = 1;
    return SpriteScript_Next(op);
}

/* 0x020D0E58 SPRITE_CMD_SET_ANIM. op[1] sprite, op[2] animation, op[3] its rounds, op[4] and op[5] the next one, 0 = none */
s16 *SpriteScript_SetAnim(SpriteGroup *group, s16 *op)
{
    s32 i = op[1];
    s32 nextAnim = op[4];
    s32 nextRounds = op[5];

    Sprite_SetAnim(group->screen != 1, group->tracks[i].sprite, op[2], op[3]);
    if (nextAnim > 0) {
        group->tracks[i].nextAnim = nextAnim;
        group->tracks[i].nextRounds = nextRounds;
    } else {
        group->tracks[i].nextAnim = -1;
        group->tracks[i].nextRounds = -1;
    }
    group->unread30 = 1;
    return SpriteScript_Next(op);
}

/* 0x020D0EEC SPRITE_CMD_SET_ORDER. op[1] sprite, op[2] order */
s16 *SpriteScript_SetOrder(SpriteGroup *group, s16 *op)
{
    Sprite_SetOrder(group->screen != 1, group->tracks[op[1]].sprite, op[2]);
    group->unread30 = 1;
    return SpriteScript_Next(op);
}

/* From here on the same function for one of the two screens. main: SCREEN_MAIN (or any number but 0) or SCREEN_SUB. */

/* 0x020D0F38 number of the new sprite */
s32 Sprite_Create(s32 main, u16 image, s32 x, s32 y, u16 palette, u16 paletteRow)
{
    if (main != 0) {
        return Sprite_CreateMain(image, x, y, palette, paletteRow);
    }
    return Sprite_CreateSub(image, x, y, palette, paletteRow);
}

/* 0x020D0F7C */
void Sprite_Delete(s32 main, s32 sprite)
{
    if (main != 0) {
        Sprite_DeleteMain(sprite);
        return;
    }
    Sprite_DeleteSub(sprite);
}

/* 0x020D0F9C rounds: ANIM_FOREVER or their number */
void Sprite_SetAnim(s32 main, s32 sprite, s16 anim, s16 rounds)
{
    if (main != 0) {
        Sprite_SetAnimMain(sprite, anim, rounds);
    } else {
        Sprite_SetAnimSub(sprite, anim, rounds);
    }
}

/* 0x020D0FC8 */
u8 Sprite_GetAnim(s32 main, s32 sprite)
{
    if (main != 0) {
        return Sprite_GetAnimMain(sprite);
    }
    return Sprite_GetAnimSub(sprite);
}

/* 0x020D0FE8 flags: SPRITE_... */
void Sprite_SetFlags(s32 main, s32 sprite, u16 flags)
{
    if (main != 0) {
        Sprite_SetFlagsMain(sprite, flags);
        return;
    }
    Sprite_SetFlagsSub(sprite, flags);
}

/* 0x020D100C */
void Sprite_AddFlags(s32 main, s32 sprite, u16 flags)
{
    if (main != 0) {
        Sprite_AddFlagsMain(sprite, flags);
        return;
    }
    Sprite_AddFlagsSub(sprite, flags);
}

/* 0x020D1030 */
void Sprite_ClearFlags(s32 main, s32 sprite, u16 flags)
{
    if (main != 0) {
        Sprite_ClearFlagsMain(sprite, flags);
        return;
    }
    Sprite_ClearFlagsSub(sprite, flags);
}

/* 0x020D1054 the sprite itself (Sprite in sprites.c) */
void *Sprite_Get(s32 main, s32 sprite)
{
    if (main != 0) {
        return Sprite_GetMain(sprite);
    }
    return Sprite_GetSub(sprite);
}

/* 0x020D1074 */
void Sprite_SetPos(s32 main, s32 sprite, u16 x, u16 y)
{
    if (main != 0) {
        Sprite_SetPosMain(sprite, x, y);
    } else {
        Sprite_SetPosSub(sprite, x, y);
    }
}

/* 0x020D10A0 against the backgrounds, 0 = in front */
void Sprite_SetPriority(s32 main, s32 sprite, u16 priority)
{
    if (main != 0) {
        Sprite_SetPriorityMain(sprite, priority);
        return;
    }
    Sprite_SetPrioritySub(sprite, priority);
}

/* 0x020D10C4 among the sprites */
void Sprite_SetOrder(s32 main, s32 sprite, u16 order)
{
    if (main != 0) {
        Sprite_SetOrderMain(sprite, order);
        return;
    }
    Sprite_SetOrderSub(sprite, order);
}

/* 0x020D10E8 */
s32 Sprite_IsAnimDone(s32 main, s32 sprite)
{
    if (main != 0) {
        return Sprite_IsAnimDoneMain(sprite);
    }
    return Sprite_IsAnimDoneSub(sprite);
}

/* 0x020D1108 its slot. kind: number of its graphics, as Species_GetCharacter gives it */
s32 Character_Create(s32 main, u16 kind, s16 x, s16 y, u16 palette)
{
    if (main != 0) {
        return Character_CreateMain(kind, x, y, palette);
    }
    return Character_CreateSub(kind, x, y, palette);
}

/* 0x020D113C */
void Character_Remove(s32 main, s32 slot)
{
    if (main != 0) {
        Character_RemoveMain(slot);
        return;
    }
    Character_RemoveSub(slot);
}

/* 0x020D115C flags: CHARACTER_... */
void Character_SetFlags(s32 main, s32 slot, s32 flags)
{
    if (main != 0) {
        Character_SetFlagsMain(slot, flags);
        return;
    }
    Character_SetFlagsSub(slot, flags);
}

/* 0x020D1180 the character itself (MapCharacter in characters.c) */
void *Character_Get(s32 main, s32 slot)
{
    if (main != 0) {
        return Character_GetMain(slot);
    }
    return Character_GetSub(slot);
}

/* 0x020D11A0 among the sprites */
void Character_SetOrder(s32 main, s32 slot, u16 order)
{
    if (main != 0) {
        Character_SetOrderMain(slot, order);
        return;
    }
    Character_SetOrderSub(slot, order);
}

/* 0x020D11C4 place among the layers of the map, 2 to 4 */
void Character_SetMapPriority(s32 main, s32 slot, u16 place)
{
    if (main != 0) {
        Character_SetMapPriorityMain(slot, place);
        return;
    }
    Character_SetMapPrioritySub(slot, place);
}

/* 0x020D11E8 lets it walk about within an area */
void Character_Wander(s32 main, s32 slot, s32 width, s32 height)
{
    if (main != 0) {
        Character_WanderMain(slot, width, height);
    } else {
        Character_WanderSub(slot, width, height);
    }
}

/* 0x020D1214 */
void Character_StopWander(s32 main, s32 slot)
{
    if (main != 0) {
        Character_StopWanderMain(slot);
        return;
    }
    Character_StopWanderSub(slot);
}

/* 0x020D1234 */
void Character_ResumeWander(s32 main, s32 slot)
{
    if (main != 0) {
        Character_ResumeWanderMain(slot);
        return;
    }
    Character_ResumeWanderSub(slot);
}

/* 0x020D1254 */
void Character_TurnOff(s32 main, s32 slot)
{
    if (main != 0) {
        Character_TurnOffMain(slot);
        return;
    }
    Character_TurnOffSub(slot);
}

/* 0x020D1274 it does nothing by itself any more */
void Character_ActionOff(s32 main, s32 slot)
{
    if (main != 0) {
        Character_ActionOffMain(slot);
        return;
    }
    Character_ActionOffSub(slot);
}

/* 0x020D1294 has the map come to the place of Map_ScrollTo? */
s32 Map_IsScrollDone(s32 main)
{
    if (main != 0) {
        return Map_IsScrollDoneMain();
    }
    return Map_IsScrollDoneSub();
}

/* 0x020D12B0 the map stays where it is now */
void Map_StopScroll(s32 main)
{
    if (main != 0) {
        Map_StopScrollMain();
        return;
    }
    Map_StopScrollSub();
}

/* 0x020D12CC where the map stands in pixels (the whole part of two numbers in 16.16), and its size; width and height may be 0 */
void Map_GetScroll(s32 main, s16 *x, s16 *y, void *width, void *height)
{
    s16 xFixed[2];
    s16 yFixed[2];

    if (main != 0) {
        Map_GetScrollMain(xFixed, yFixed, width, height);
    } else {
        Map_GetScrollSub(xFixed, yFixed, width, height);
    }
    *x = xFixed[1];
    *y = yFixed[1];
}

/* 0x020D131C moves the map to a place; speed: pixels in a frame, -1 = at once */
void Map_ScrollTo(s32 main, s16 x, s16 y, s32 speed)
{
    if (main != 0) {
        Map_ScrollToMain(x, y, speed);
    } else {
        Map_ScrollToSub(x, y, speed);
    }
}

/* 0x020D1348 the rectangle that its picture takes */
Rect16 Character_GetBox(s32 main, s32 slot)
{
    if (main != 0) {
        return Character_GetBoxMain(slot);
    }
    return Character_GetBoxSub(slot);
}

/* 0x020D13CC does the point lie on the picture of the sprite? */
s32 Sprite_HasPoint(s32 main, u16 sprite, s16 x, s16 y)
{
    if (main != 0) {
        return Sprite_ContainsMain(sprite, x, y);
    }
    return Sprite_ContainsSub(sprite, x, y);
}

/* 0x020D13F8 loads a picture and shows it on a layer. graphics: BgGraphics, to free it with Background_Free */
void Background_Load(s32 main, void *graphics, s32 graphic, u16 layer, u16 palette)
{
    if (main != 0) {
        Background_LoadMain(graphics, graphic, layer, palette);
        return;
    }
    Background_LoadSub(graphics, graphic, layer, palette);
}
