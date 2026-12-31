/* arm9 0x020CF2E0-0x020D142C, 66 functions: groups of sprites that a script moves, scales and animates, and the
 * functions that choose between the two screens. Written by hand from src\arm9\func_<ADDR>.c; functions are in ROM order.
 *   .data 0x0212EAAC-0x0212EB2C, .bss 0x021F7F80-0x021F8144
 * Edge in front is UNDECIDABLE: as one file with arm9_020ce934.c everything matches as well. It stands here because in front of this
 * table (0x80 bytes) stands one of 0x1020 bytes, and 020CF2E0 is the first function that uses this file's variables. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/arm9_lib.h"
#include "shared/heap.h"
#include "shared/ov00.h"
#include "shared/structs.h"
#include "shared/structs_h.h"

#define GROUPS 8

/* the object of 0207C2F4 and 0207C338 (Sprite in arm9_0207a51c.c), only what this file uses */
typedef struct {
    u8 pad0[2];
    s16 x;                  /* 0x02 */
    u8 pad4[2];
    s16 y;                  /* 0x06 */
    u8 pad8[0x12];
    u16 flags;              /* 0x1a */
    u8 pad1c[0x18];
    s16 loopMax;            /* 0x34 */
    u8 pad36[6];
    s16 scaleXFrac;         /* 0x3c: scale, 16.16, written in halves */
    s16 scaleXInt;
    s16 scaleYFrac;         /* 0x40 */
    s16 scaleYInt;
} Sprite;

/* one sprite of a group, 0x20 bytes. A mode is -1 = done, 0 = at once, 1 = half of the way, 2 to 7 = in steps */
typedef struct {
    s32 sprite;
    s16 xEnd;               /* 0x04 */
    s16 yEnd;
    s16 xMode;              /* 0x08 */
    s16 yMode;
    s16 xWait;              /* 0x0c */
    s16 yWait;
    s16 scaleX;             /* 0x10: percent */
    s16 scaleY;
    s16 scaleXEnd;          /* 0x14 */
    s16 scaleYEnd;
    s16 scaleXMode;         /* 0x18 */
    s16 scaleYMode;
    s16 next;               /* 0x1c: sequence to play when this one is over, -1 = none */
    s16 nextLoops;
} SpriteTrack;

/* 0x38 bytes */
typedef struct {
    u8 used : 1;
    u8 screen : 1;          /* 1 = 0207AAA8 and its family, 0 = 0207A944 and its family */
    u8 unk0_2 : 6;
    s16 *script;            /* 0x04 */
    SpriteTrack *tracks;    /* 0x08: count entries */
    s32 count;
    s32 vars[8];            /* 0x10: of the script */
    s32 unk30;
    u16 done;               /* 0x34: bit n = a branch of the block on level n has run */
    s16 level;              /* 0x36: of the script's blocks */
} SpriteGroup;

/* the task object */
typedef struct {
    void (*update)(void);
    u8 pad4[0xc];
    void (*end)(void);      /* 0x10 */
    u8 pad14[8];
    SpriteGroup *groups;    /* 0x1c: GROUPS entries */
} SpriteGroupTask;

/* one command of the script */
typedef struct {
    s32 size;               /* in halfwords */
    s16 *(*run)(SpriteGroup *group, s16 *op);
} ScriptCommand;

s16 *func_arm9_020D0650(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0668(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0680(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0690(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D078C(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D07E0(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0834(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0870(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D08AC(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D08B4(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0A74(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0B58(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0DCC(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0E04(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0E58(SpriteGroup *group, s16 *op);
s16 *func_arm9_020D0EEC(SpriteGroup *group, s16 *op);

static ScriptCommand data_0212EAAC[16] = {
    { 1, func_arm9_020D0650 },
    { 2, func_arm9_020D0668 },      /* label */
    { 1, func_arm9_020D0680 },
    { 3, func_arm9_020D0690 },      /* show or hide */
    { 5, func_arm9_020D078C },      /* x */
    { 5, func_arm9_020D07E0 },      /* y */
    { 4, func_arm9_020D0834 },      /* scale x */
    { 4, func_arm9_020D0870 },      /* scale y */
    { 4, func_arm9_020D08B4 },      /* if */
    { 1, func_arm9_020D0A74 },      /* else */
    { 4, func_arm9_020D0B58 },      /* else if */
    { 1, func_arm9_020D0DCC },      /* end if */
    { 3, func_arm9_020D0E04 },
    { 6, func_arm9_020D0E58 },      /* sequence */
    { 3, func_arm9_020D0EEC },
    { 1, func_arm9_020D08AC },      /* end of the script */
};

/* variables without a value are laid out in reverse order of definition */
static SpriteGroup data_021F7F84[GROUPS] __attribute__((aligned(4))); /* aligned(4): accepted form of src 020CFF64 */
static s32 data_021F7F80;           /* id of the task, 0 = none */

void func_arm9_020CFF64(SpriteGroupTask *task);
void func_arm9_020CFFC8(void);
void func_arm9_020CFFFC(void);
void func_arm9_020D0040(SpriteGroup *group);
s16 *func_arm9_020D05F8(s16 *op);
s16 *func_arm9_020D0610(s16 *op, s32 label);
void func_arm9_020D0F9C(s32 sub, s32 i, s16 c, s16 d);
u8 func_arm9_020D0FC8(s32 sub, s32 i);
void func_arm9_020D0FE8(s32 sub, s32 i, u16 v);
void func_arm9_020D100C(s32 sub, s32 i, u16 v);
void func_arm9_020D1030(s32 sub, s32 i, u16 v);
void *func_arm9_020D1054(s32 sub, s32 i);
void func_arm9_020D10C4(s32 sub, s32 i, u16 v);
s32 func_arm9_020D10E8(s32 sub, s32 i);
s32 func_arm9_020D13CC(s32 sub, u16 a, s16 x, s16 y);

/* 0x020CF2E0 */
void func_arm9_020CF2E0(void)
{
    SpriteGroupTask *task = sub_02082320(func_arm9_020CFFC8, 0x400);

    data_021F7F80 = sub_020824b8(task);
    func_arm9_020CFF64(task);
}

/* 0x020CF314: makes a group of sprites; its number or -1 */
s32 func_arm9_020CF314(void *table, s32 count, s32 base, s32 screen)
{
    SpriteEntry *entries = table;
    SpriteGroupTask *task;
    SpriteGroup *group;
    SpriteTrack *tracks;
    s32 found;
    s32 i;
    s32 k;
    s32 sprite;

    if (data_021F7F80 == 0) {
        return -1;
    }
    if (entries == 0 || count <= 0) {
        return -1;
    }
    task = sub_02082478(data_021F7F80);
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
    group->screen = (screen != 0) ? 1 : 0;
    group->script = 0;
    group->count = count;
    group->tracks = 0;
    if (group->count > 0) {
        tracks = HeapAlloc(group->count * sizeof(SpriteTrack), 4);
        group->tracks = tracks;
        sub_02007528(tracks, 0, group->count * sizeof(SpriteTrack));
    }
    for (k = 0; k < 8; k++) {
        group->vars[k] = 0;
    }
    for (i = 0; i < count; i++) {
        if (group->screen == 1) {
            sprite = sub_0207aaa8(entries[i].id, entries[i].x, entries[i].y, (u16)(base + entries[i].pal), entries[i].unk7);
            sub_0207d358(sprite, entries[i].unk8);
            sub_0207d298(sprite, entries[i].unk9);
            if (entries[i].unkA >= 0) {
                sub_0207c078(sprite, entries[i].unkA, entries[i].unkC);
            }
        } else {
            sprite = sub_0207a944(entries[i].id, entries[i].x, entries[i].y, base + entries[i].pal, entries[i].unk7);
            sub_0207d320(sprite, entries[i].unk8);
            sub_0207d260(sprite, entries[i].unk9);
            if (entries[i].unkA >= 0) {
                sub_0207c034(sprite, entries[i].unkA, entries[i].unkC);
            }
        }
        group->tracks[i].sprite = sprite;
        group->tracks[i].xEnd = entries[i].x;
        group->tracks[i].yEnd = entries[i].y;
        group->tracks[i].xMode = -1;
        group->tracks[i].yMode = -1;
        group->tracks[i].xWait = 0;
        group->tracks[i].yWait = 0;
        group->tracks[i].scaleX = 100;
        group->tracks[i].scaleY = 100;
        group->tracks[i].scaleXEnd = 100;
        group->tracks[i].scaleYEnd = 100;
        group->tracks[i].scaleXMode = -1;
        group->tracks[i].scaleYMode = -1;
    }
    return found;
}

/* 0x020CF668 */
s32 func_arm9_020CF668(s32 i, void *script)
{
    SpriteGroupTask *task;
    SpriteGroup *group;

    if (data_021F7F80 == 0) {
        return 0;
    }
    task = sub_02082478(data_021F7F80);
    group = &task->groups[i];
    if (group->used == 0) {
        return 0;
    }
    group->script = script;
    return 1;
}

/* 0x020CF6BC: ends a group */
s32 func_arm9_020CF6BC(s32 idx)
{
    SpriteGroupTask *task;
    SpriteGroup *group;
    s32 i;

    if (data_021F7F80 == 0) {
        return 0;
    }
    if (idx < 0 || idx >= GROUPS) {
        return 0;
    }
    task = sub_02082478(data_021F7F80);
    group = &task->groups[idx];
    if (group->used == 0) {
        return 0;
    }
    for (i = 0; i < group->count; i++) {
        if (group->screen == 1) {
            sub_0207ad14(group->tracks[i].sprite);
        } else {
            sub_0207ac54(group->tracks[i].sprite);
        }
    }
    if (group->count > 0) {
        HeapFree(group->tracks);
        group->tracks = 0;
        group->count = 0;
    }
    group->used = 0;
    sub_02007528(group, 0, sizeof(SpriteGroup));
    return 1;
}

/* 0x020CF7C0: runs the script from a label on */
s32 func_arm9_020CF7C0(s32 idx, s32 label)
{
    SpriteGroupTask *task;
    SpriteGroup *group;
    s16 *op;
    s16 *(*run)(SpriteGroup *group, s16 *op);

    if (data_021F7F80 == 0) {
        return 0;
    }
    if (idx < 0 || idx >= GROUPS) {
        return 0;
    }
    task = sub_02082478(data_021F7F80);
    group = &task->groups[idx];
    if (group->used == 0) {
        return 0;
    }
    op = func_arm9_020D0610(group->script, label);
    if (op == 0) {
        return 0;
    }
    group->done = 0;
    group->level = 0;
    while (op != 0) {
        run = data_0212EAAC[*op].run;
        if (run == 0) {
            op = 0;
        } else {
            op = run(group, op);
        }
    }
    return 1;
}

/* 0x020CF88C: sets a variable of the script */
s32 func_arm9_020CF88C(s32 idx, s32 var, s32 value)
{
    SpriteGroupTask *task;
    SpriteGroup *group;

    if (data_021F7F80 == 0) {
        return 0;
    }
    if (idx < 0 || idx >= GROUPS) {
        return 0;
    }
    task = sub_02082478(data_021F7F80);
    group = &task->groups[idx];
    if (group->used == 0) {
        return 0;
    }
    if (var < 0 || var >= 8) {
        return 0;
    }
    group->vars[var] = value;
    return 1;
}

/* 0x020CF91C: number of a sprite */
s32 func_arm9_020CF91C(s32 idx, s32 track)
{
    SpriteGroupTask *task;
    SpriteGroup *group;

    if (data_021F7F80 == 0) {
        return -1;
    }
    if (idx < 0 || idx >= GROUPS) {
        return -1;
    }
    task = sub_02082478(data_021F7F80);
    group = &task->groups[idx];
    if (group->used == 0) {
        return -1;
    }
    if (track < 0 || track >= group->count) {
        return -1;
    }
    return group->tracks[track].sprite;
}

/* 0x020CF9A8: is something still going on? track < 0: with any sprite. what: 1 visible, 2 x, 4 y, 8 sequence */
s32 func_arm9_020CF9A8(s32 idx, s32 track, u32 what)
{
    s32 busy = 0;
    SpriteGroupTask *task;
    SpriteGroup *group;
    s32 end;
    Sprite *sprite;

    if (data_021F7F80 == 0) {
        return busy;
    }
    if (idx < 0 || idx >= GROUPS) {
        return 0;
    }
    task = sub_02082478(data_021F7F80);
    group = &task->groups[idx];
    if (track < 0) {
        end = group->count;
        track = 0;
    } else {
        end = track + 1;
    }
    for (; track < end; track++) {
        if (what & 1) {
            if (group->screen == 1) {
                sprite = sub_0207c338(group->tracks[track].sprite);
            } else {
                sprite = sub_0207c2f4(group->tracks[track].sprite);
            }
            if (sprite->flags & 0x10) {
                busy = 1;
                break;
            }
        }
        if (what & 2) {
            if (group->tracks[track].xMode != -1) {
                busy = 1;
                break;
            }
        }
        if (what & 4) {
            if (group->tracks[track].yMode != -1) {
                busy = 1;
                break;
            }
        }
        if (what & 8) {
            if (func_arm9_020D10E8(group->screen == 1 ? 0 : 1, group->tracks[track].sprite) != 0) {
                busy = 1;
                break;
            }
            sprite = func_arm9_020D1054(group->screen == 1 ? 0 : 1, group->tracks[track].sprite);
            if (sprite->loopMax < 0) {
                busy = 1;
                break;
            }
        }
    }
    return busy;
}

/* 0x020CFB40: the sprite that stands at a place, or -1. track < 0: any */
s32 func_arm9_020CFB40(s32 idx, s32 track, s32 x, s32 y)
{
    SpriteGroupTask *task;
    SpriteGroup *group;
    s32 end;

    if (data_021F7F80 == 0) {
        return 0;
    }
    if (idx < 0 || idx >= GROUPS) {
        return 0;
    }
    task = sub_02082478(data_021F7F80);
    group = &task->groups[idx];
    if (sub_020cc8e4(group->screen == 1) == 0) {
        return -1;
    }
    if (track < 0) {
        end = group->count;
        track = 0;
    } else {
        end = track + 1;
    }
    for (; track < end; track++) {
        if (func_arm9_020D13CC(group->screen != 1, group->tracks[track].sprite, x, y) != 0) {
            return track;
        }
    }
    return -1;
}

/* 0x020CFC44: plays a sequence. The original tests idx > 8 here and in the next four functions, so 8 passes */
void func_arm9_020CFC44(s32 idx, s32 track, s32 sequence, s32 loops)
{
    SpriteGroupTask *task = sub_02082478(data_021F7F80);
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
    func_arm9_020D0F9C(group->screen != 1, group->tracks[track].sprite, sequence, loops);
    group->tracks[track].next = -1;
    group->tracks[track].nextLoops = -1;
}

/* 0x020CFD04 */
void func_arm9_020CFD04(s32 idx, s32 track)
{
    SpriteGroupTask *task = sub_02082478(data_021F7F80);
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
    func_arm9_020D1030(group->screen != 1, group->tracks[track].sprite, 0x10);
}

/* 0x020CFD94 */
void func_arm9_020CFD94(s32 idx, s32 track)
{
    SpriteGroupTask *task = sub_02082478(data_021F7F80);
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
    func_arm9_020D0FE8(group->screen != 1, group->tracks[track].sprite, 0x10);
}

/* 0x020CFE24 */
void func_arm9_020CFE24(s32 idx, s32 track, s32 x, s32 mode)
{
    SpriteGroupTask *task = sub_02082478(data_021F7F80);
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

/* 0x020CFEC4 */
void func_arm9_020CFEC4(s32 idx, s32 track, s32 y, s32 mode)
{
    SpriteGroupTask *task = sub_02082478(data_021F7F80);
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
void func_arm9_020CFF64(SpriteGroupTask *task)
{
    s32 i;

    task->groups = data_021F7F84;
    for (i = 0; i < GROUPS; i++) {
        sub_02007528(&task->groups[i], 0, sizeof(SpriteGroup));
    }
    task->end = func_arm9_020CFFFC;
    task->update = func_arm9_020CFFC8;
}

/* 0x020CFFC8 */
void func_arm9_020CFFC8(void)
{
    s32 i;
    SpriteGroupTask *task = sub_0208245c();

    for (i = 0; i < GROUPS; i++) {
        func_arm9_020D0040(&task->groups[i]);
    }
}

/* 0x020CFFFC */
void func_arm9_020CFFFC(void)
{
    s32 i;
    SpriteGroupTask *task = sub_0208245c();

    for (i = 0; i < GROUPS; i++) {
        sub_02007528(&task->groups[i], 0, sizeof(SpriteGroup));
    }
}

static inline Sprite *GetTrackSprite(SpriteGroup *group, const long i)
{
    return group->screen == 1 ? sub_0207c338(group->tracks[i].sprite) : sub_0207c2f4(group->tracks[i].sprite);
}

static inline BOOL IsWaitingX(SpriteGroup *group, const long i)
{
    return group->tracks[i].xWait > 0;
}

static inline BOOL IsWaitingY(SpriteGroup *group, const long i)
{
    return group->tracks[i].yWait > 0;
}

/* 0x020D0040: one frame of a group. step is not set back to 0 between the four values: the original does the same */
void func_arm9_020D0040(SpriteGroup *group)
{
    long step;
    Sprite *sprite;
    long i;

    if (!group->used) {
        return;
    }
    for (i = 0; i < group->count; i++) {
        sprite = GetTrackSprite(group, i);
        if (group->tracks[i].next >= 0 && func_arm9_020D10E8(group->screen == 1 ? 0 : 1, group->tracks[i].sprite) == 1) {
            func_arm9_020D0F9C(group->screen == 1 ? 0 : 1, group->tracks[i].sprite, group->tracks[i].next, group->tracks[i].nextLoops);
            group->tracks[i].next = -1;
            group->tracks[i].nextLoops = -1;
        }
        step = 0;

        if (group->tracks[i].xMode >= 0 && group->tracks[i].xMode < 8) {
            if (IsWaitingX(group, i)) {
                group->tracks[i].xWait--;
            } else {
                long x = sprite->x;

                group->tracks[i].xWait = 0;
                switch (group->tracks[i].xMode) {
                case 1:
                    x = (s16)((sprite->x + group->tracks[i].xEnd) / 2);
                    break;
                case 0:
                    x = group->tracks[i].xEnd;
                    break;
                case 7:
                    step += 16;
                case 6:
                    step += 8;
                case 5:
                    step += 4;
                case 4:
                    step += 2;
                case 3:
                    step += 1;
                case 2:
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
                if (sub_020cc948(sprite->x, group->tracks[i].xEnd)) {
                    sprite->x = group->tracks[i].xEnd;
                    group->tracks[i].xMode = -1;
                }
            }
        }

        if (group->tracks[i].yMode >= 0 && group->tracks[i].yMode < 8) {
            if (IsWaitingY(group, i)) {
                group->tracks[i].yWait--;
            } else {
                long y = sprite->y;

                group->tracks[i].yWait = 0;
                switch (group->tracks[i].yMode) {
                case 1:
                    y = (s16)((sprite->y + group->tracks[i].yEnd) / 2);
                    break;
                case 0:
                    y = group->tracks[i].yEnd;
                    break;
                case 7:
                    step += 16;
                case 6:
                    step += 8;
                case 5:
                    step += 4;
                case 4:
                    step += 2;
                case 3:
                    step += 1;
                case 2:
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
                if (sub_020cc948(sprite->y, group->tracks[i].yEnd)) {
                    sprite->y = group->tracks[i].yEnd;
                    group->tracks[i].yMode = -1;
                }
            }
        }

        if (group->tracks[i].scaleXMode >= 0 && group->tracks[i].scaleXMode < 8) {
            long z = group->tracks[i].scaleX;

            switch (group->tracks[i].scaleXMode) {
            case 1:
                z = (group->tracks[i].scaleX + group->tracks[i].scaleXEnd) / 2;
                break;
            case 0:
                z = group->tracks[i].scaleXEnd;
                break;
            case 7:
                step += 16;
            case 6:
                step += 8;
            case 5:
                step += 4;
            case 4:
                step += 2;
            case 3:
                step += 1;
            case 2:
                step += 1;
                z = group->tracks[i].scaleXEnd;
                if (group->tracks[i].scaleXEnd - group->tracks[i].scaleX > 0) {
                    if (group->tracks[i].scaleXEnd - group->tracks[i].scaleX > step) {
                        z = step + group->tracks[i].scaleX;
                    }
                } else {
                    if (-(group->tracks[i].scaleXEnd - group->tracks[i].scaleX) > step) {
                        z = group->tracks[i].scaleX - step;
                    }
                }
                break;
            }
            group->tracks[i].scaleX = z;
            if (z == 100) {
                sprite->scaleXInt = 1;
                sprite->scaleXFrac = 0;
            } else if (z == 0) {
                sprite->scaleXInt = 0;
                sprite->scaleXFrac = 0;
            } else {
                sprite->scaleXInt = z / 100;
                sprite->scaleXFrac = ((z % 100) << 16) / 100;
            }
            if (group->tracks[i].scaleX == group->tracks[i].xEnd) { /* error of the original: scaleXEnd and scaleXMode are meant */
                group->tracks[i].xMode = -1;
            }
        }

        if (group->tracks[i].scaleYMode >= 0 && group->tracks[i].scaleYMode < 8) {
            long w = group->tracks[i].scaleY;

            switch (group->tracks[i].scaleYMode) {
            case 1:
                w = (group->tracks[i].scaleY + group->tracks[i].scaleYEnd) / 2;
                break;
            case 0:
                w = group->tracks[i].scaleYEnd;
                break;
            case 7:
                step += 16;
            case 6:
                step += 8;
            case 5:
                step += 4;
            case 4:
                step += 2;
            case 3:
                step += 1;
            case 2:
                step += 1;
                w = group->tracks[i].scaleYEnd;
                if (group->tracks[i].scaleYEnd - group->tracks[i].scaleY > 0) {
                    if (group->tracks[i].scaleYEnd - group->tracks[i].scaleY > step) {
                        w = step + group->tracks[i].scaleY;
                    }
                } else {
                    if (-(group->tracks[i].scaleYEnd - group->tracks[i].scaleY) > step) {
                        w = group->tracks[i].scaleY - step;
                    }
                }
                break;
            }
            group->tracks[i].scaleY = w;
            if (w == 100) {
                sprite->scaleYInt = 1;
                sprite->scaleYFrac = 0;
            } else if (w == 0) {
                sprite->scaleYInt = 0;
                sprite->scaleYFrac = 0;
            } else {
                sprite->scaleYInt = w / 100;
                sprite->scaleYFrac = ((w % 100) << 16) / 100;
            }
            if (group->tracks[i].scaleY == group->tracks[i].yEnd) { /* the same error */
                group->tracks[i].yMode = -1;
            }
        }
    }
}

/* 0x020D05F8: the next command */
s16 *func_arm9_020D05F8(s16 *op)
{
    return op + data_0212EAAC[*op].size;
}

/* 0x020D0610: looks for a label */
s16 *func_arm9_020D0610(s16 *op, s32 label)
{
    if (op == 0) {
        return 0;
    }
    for (;;) {
        if (op[0] == 1 && label == op[1]) {
            return op;
        }
        op = func_arm9_020D05F8(op);
        if (op[0] == 15) {
            return 0;
        }
    }
}

/* 0x020D0650 */
s16 *func_arm9_020D0650(SpriteGroup *group, s16 *op)
{
    group->unk30 = 1;
    return func_arm9_020D05F8(op);
}

/* 0x020D0668 */
s16 *func_arm9_020D0668(SpriteGroup *group, s16 *op)
{
    group->unk30 = 1;
    return func_arm9_020D05F8(op);
}

/* 0x020D0680 */
s16 *func_arm9_020D0680(SpriteGroup *group, s16 *op)
{
    group->unk30 = 1;
    return 0;
}

/* 0x020D0690: op[1] track, -1 = all; op[2] 0 = show, else hide */
s16 *func_arm9_020D0690(SpriteGroup *group, s16 *op)
{
    s32 start;
    s32 end;
    s32 i;
    s32 hide;
    Sprite *sprite;

    hide = (op[2] != 0);
    start = op[1];
    if (start < 0) {
        start = 0;
        end = group->count;
    } else {
        end = start + 1;
    }
    group->unk30 = 1;
    for (i = start; i < end; i++) {
        sprite = func_arm9_020D1054(group->screen != 1, group->tracks[i].sprite);
        if (hide == 0) {
            if (sprite->flags & 0x10) {
                group->unk30 = 0;
            }
            func_arm9_020D100C(group->screen != 1, group->tracks[i].sprite, 0x10);
        } else {
            if (!(sprite->flags & 0x10)) {
                group->unk30 = 0;
            }
            func_arm9_020D1030(group->screen != 1, group->tracks[i].sprite, 0x10);
        }
    }
    return func_arm9_020D05F8(op);
}

/* 0x020D078C: op[1] track, op[2] end, op[3] mode, op[4] frames to wait */
s16 *func_arm9_020D078C(SpriteGroup *group, s16 *op)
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
    group->unk30 = 1;
    return func_arm9_020D05F8(op);
}

/* 0x020D07E0 */
s16 *func_arm9_020D07E0(SpriteGroup *group, s16 *op)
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
    group->unk30 = 1;
    return func_arm9_020D05F8(op);
}

/* 0x020D0834 */
s16 *func_arm9_020D0834(SpriteGroup *group, s16 *op)
{
    s16 i = op[1];
    s16 end = op[2];
    s16 mode = op[3];

    group->tracks[i].scaleXEnd = end;
    group->tracks[i].scaleXMode = mode;
    group->unk30 = 1;
    return func_arm9_020D05F8(op);
}

/* 0x020D0870 */
s16 *func_arm9_020D0870(SpriteGroup *group, s16 *op)
{
    s16 i = op[1];
    s16 end = op[2];
    s16 mode = op[3];

    group->tracks[i].scaleYEnd = end;
    group->tracks[i].scaleYMode = mode;
    group->unk30 = 1;
    return func_arm9_020D05F8(op);
}

/* 0x020D08AC */
s16 *func_arm9_020D08AC(SpriteGroup *group, s16 *op)
{
    return 0;
}

/* 0x020D08B4: op[1] kind of comparison, op[2] variable, op[3] value. With another kind than 0 to 5 the original uses `ok` unset */
s16 *func_arm9_020D08B4(SpriteGroup *group, s16 *op)
{
    u32 ok;
    u32 f;
    s16 level;
    s32 value;
    s32 var;
    s32 kind;

    kind = op[1];
    var = op[2];
    value = op[3];
    group->level = group->level + 1;
    switch (kind) {
    case 0:
        ok = value == group->vars[var];
        break;
    case 1:
        ok = value != group->vars[var];
        break;
    case 2:
        ok = group->vars[var] <= value;
        break;
    case 3:
        ok = group->vars[var] < value;
        break;
    case 4:
        ok = group->vars[var] >= value;
        break;
    case 5:
        ok = group->vars[var] > value;
        break;
    }
    if (ok == 1) {
        group->done = group->done | (1 << group->level);
        group->unk30 = 1;
        return func_arm9_020D05F8(op);
    }
    level = group->level;
    f = 1;
    do {
        op = func_arm9_020D05F8(op);
        switch (op[0]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            break;
        case 8:
            group->level = group->level + 1;
            break;
        case 9:
        case 10:
            if (group->level < level) {
                f = 0;
            } else if (group->level == level) {
                f = 0;
            }
            break;
        case 11:
            if (group->level == level) {
                f = 0;
            } else {
                group->level = group->level - 1;
            }
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        }
    } while (f != 0);
    group->unk30 = 1;
    return op;
}

/* 0x020D0A74 */
s16 *func_arm9_020D0A74(SpriteGroup *group, s16 *op)
{
    s32 r;
    s32 level;
    s32 z1;
    s32 z2;

    level = group->level;
    r = 1;
    if ((group->done & (r << level)) == 0) {
        group->done = group->done | (r << level);
        group->unk30 = r;
        return func_arm9_020D05F8(op);
    }
    z1 = 0;
    z2 = z1;
    do {
        op = func_arm9_020D05F8(op);
        switch ((u32)op[0]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        case 8:
            group->level = group->level + 1;
            break;
        case 9:
        case 10:
            if (group->level < level) {
                r = z2;
            }
            break;
        case 11:
            if (group->level == level) {
                r = z1;
            } else {
                group->level--;
            }
            break;
        }
    } while (r != 0);
    group->unk30 = 1;
    return op;
}

/* 0x020D0B58: as 020D08B4, `ok` included */
s16 *func_arm9_020D0B58(SpriteGroup *group, s16 *op)
{
    u32 ok;
    u32 f;
    u32 g;
    s16 level;
    s32 value;
    s32 var;
    s32 kind;

    level = group->level;
    f = 1;
    kind = op[1];
    var = op[2];
    value = op[3];
    if ((group->done & (1 << level)) == 0) {
        switch (kind) {
        case 0:
            ok = value == group->vars[var];
            break;
        case 1:
            ok = value != group->vars[var];
            break;
        case 2:
            ok = group->vars[var] <= value;
            break;
        case 3:
            ok = group->vars[var] < value;
            break;
        case 4:
            ok = group->vars[var] >= value;
            break;
        case 5:
            ok = group->vars[var] > value;
            break;
        }
        if (ok == 1) {
            group->done |= (1 << level);
            group->unk30 = 1;
            return func_arm9_020D05F8(op);
        }
        g = 1;
        do {
            op = func_arm9_020D05F8(op);
            switch (op[0]) {
            case 8:
                group->level = group->level + 1;
                break;
            case 9:
            case 10:
                if (group->level < level) {
                    g = 0;
                } else if (group->level == level) {
                    g = 0;
                }
                break;
            case 11:
                if (group->level == level) {
                    g = 0;
                } else {
                    group->level = group->level - 1;
                }
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 12:
            case 13:
            case 14:
            case 15:
                break;
            }
        } while (g != 0);
        group->unk30 = 1;
        return op;
    }
    do {
        op = func_arm9_020D05F8(op);
        switch (op[0]) {
        case 8:
            group->level = group->level + 1;
            break;
        case 9:
        case 10:
            if (group->level < level) {
                f = 0;
            }
            break;
        case 11:
            if (group->level == level) {
                f = 0;
            } else {
                group->level--;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        }
    } while (f != 0);
    group->unk30 = 1;
    return op;
}

/* 0x020D0DCC */
s16 *func_arm9_020D0DCC(SpriteGroup *group, s16 *op)
{
    group->done = group->done & ~(1 << group->level);
    group->level = group->level - 1;
    group->unk30 = 1;
    return func_arm9_020D05F8(op);
}

/* 0x020D0E04: op[1] variable, op[2] track: result of 0207C0BC into the variable */
s16 *func_arm9_020D0E04(SpriteGroup *group, s16 *op)
{
    s32 var = op[1];

    group->vars[var] = func_arm9_020D0FC8(group->screen != 1, group->tracks[op[2]].sprite);
    group->unk30 = 1;
    return func_arm9_020D05F8(op);
}

/* 0x020D0E58: op[1] track, op[2] and op[3] sequence, op[4] and op[5] the next one, 0 = none */
s16 *func_arm9_020D0E58(SpriteGroup *group, s16 *op)
{
    s32 i = op[1];
    s32 next = op[4];
    s32 nextLoops = op[5];

    func_arm9_020D0F9C(group->screen != 1, group->tracks[i].sprite, op[2], op[3]);
    if (next > 0) {
        group->tracks[i].next = next;
        group->tracks[i].nextLoops = nextLoops;
    } else {
        group->tracks[i].next = -1;
        group->tracks[i].nextLoops = -1;
    }
    group->unk30 = 1;
    return func_arm9_020D05F8(op);
}

/* 0x020D0EEC */
s16 *func_arm9_020D0EEC(SpriteGroup *group, s16 *op)
{
    func_arm9_020D10C4(group->screen != 1, group->tracks[op[1]].sprite, op[2]);
    group->unk30 = 1;
    return func_arm9_020D05F8(op);
}

/* 0x020D0F38: from here on: the same function for one of the two screens */
s32 func_arm9_020D0F38(s32 sub, u16 b, s32 x, s32 y, u16 e, u16 f)
{
    if (sub != 0) {
        return sub_0207a944(b, x, y, e, f);
    }
    return sub_0207aaa8(b, x, y, e, f);
}

/* 0x020D0F7C */
void func_arm9_020D0F7C(s32 sub, s32 i)
{
    if (sub != 0) {
        sub_0207ac54(i);
        return;
    }
    sub_0207ad14(i);
}

/* 0x020D0F9C */
void func_arm9_020D0F9C(s32 sub, s32 i, s16 c, s16 d)
{
    if (sub != 0) {
        sub_0207c034(i, c, d);
    } else {
        sub_0207c078(i, c, d);
    }
}

/* 0x020D0FC8 */
u8 func_arm9_020D0FC8(s32 sub, s32 i)
{
    if (sub != 0) {
        return sub_0207c0bc(i);
    }
    return sub_0207c0f8(i);
}

/* 0x020D0FE8 */
void func_arm9_020D0FE8(s32 sub, s32 i, u16 v)
{
    if (sub != 0) {
        sub_0207c1b4(i, v);
        return;
    }
    sub_0207c1e8(i, v);
}

/* 0x020D100C */
void func_arm9_020D100C(s32 sub, s32 i, u16 v)
{
    if (sub != 0) {
        sub_0207c21c(i, v);
        return;
    }
    sub_0207c250(i, v);
}

/* 0x020D1030 */
void func_arm9_020D1030(s32 sub, s32 i, u16 v)
{
    if (sub != 0) {
        sub_0207c284(i, v);
        return;
    }
    sub_0207c2bc(i, v);
}

/* 0x020D1054 */
void *func_arm9_020D1054(s32 sub, s32 i)
{
    if (sub != 0) {
        return sub_0207c2f4(i);
    }
    return sub_0207c338(i);
}

/* 0x020D1074 */
void func_arm9_020D1074(s32 sub, s32 i, u16 x, u16 y)
{
    if (sub != 0) {
        sub_0207c37c(i, x, y);
    } else {
        sub_0207c3c8(i, x, y);
    }
}

/* 0x020D10A0 */
void func_arm9_020D10A0(s32 sub, s32 i, u16 v)
{
    if (sub != 0) {
        sub_0207d260(i, v);
        return;
    }
    sub_0207d298(i, v);
}

/* 0x020D10C4 */
void func_arm9_020D10C4(s32 sub, s32 i, u16 v)
{
    if (sub != 0) {
        sub_0207d320(i, v);
        return;
    }
    sub_0207d358(i, v);
}

/* 0x020D10E8 */
s32 func_arm9_020D10E8(s32 sub, s32 i)
{
    if (sub != 0) {
        return sub_0207d390(i);
    }
    return sub_0207d400(i);
}

/* 0x020D1108 */
s32 func_arm9_020D1108(s32 sub, u16 b, s16 x, s16 y, u16 e)
{
    if (sub != 0) {
        return sub_02060560(b, x, y, e);
    }
    return sub_02060a74(b, x, y, e);
}

/* 0x020D113C */
void func_arm9_020D113C(s32 sub, s32 i)
{
    if (sub != 0) {
        sub_02061ca8(i);
        return;
    }
    sub_02061d5c(i);
}

/* 0x020D115C */
void func_arm9_020D115C(s32 sub, s32 i, s32 v)
{
    if (sub != 0) {
        sub_02061958(i, v);
        return;
    }
    sub_02061a00(i, v);
}

/* 0x020D1180 */
void *func_arm9_020D1180(s32 sub, s32 i)
{
    if (sub != 0) {
        return sub_02062338(i);
    }
    return sub_02062370(i);
}

/* 0x020D11A0 */
void func_arm9_020D11A0(s32 sub, s32 i, u16 v)
{
    if (sub != 0) {
        sub_02066f3c(i, v);
        return;
    }
    sub_02066f54(i, v);
}

/* 0x020D11C4 */
void func_arm9_020D11C4(s32 sub, s32 i, u16 v)
{
    if (sub != 0) {
        sub_02066dcc(i, v);
        return;
    }
    sub_02066e84(i, v);
}

/* 0x020D11E8 */
void func_arm9_020D11E8(s32 sub, s32 b, s32 c, s32 d)
{
    if (sub != 0) {
        sub_020641b4(b, c, d);
    } else {
        sub_02064224(b, c, d);
    }
}

/* 0x020D1214 */
void func_arm9_020D1214(s32 sub, s32 i)
{
    if (sub != 0) {
        sub_02064294(i);
        return;
    }
    sub_020642b0(i);
}

/* 0x020D1234 */
void func_arm9_020D1234(s32 sub, s32 i)
{
    if (sub != 0) {
        sub_020642cc(i);
        return;
    }
    sub_020642e8(i);
}

/* 0x020D1254 */
void func_arm9_020D1254(s32 sub, s32 i)
{
    if (sub != 0) {
        sub_02066c34(i);
        return;
    }
    sub_02066c44(i);
}

/* 0x020D1274 */
void func_arm9_020D1274(s32 sub, s32 i)
{
    if (sub != 0) {
        sub_02066cb4(i);
        return;
    }
    sub_02066cc4(i);
}

/* 0x020D1294 */
s32 func_arm9_020D1294(s32 sub)
{
    if (sub != 0) {
        return func_ov00_02203EA0();
    }
    return func_ov00_02203EC4();
}

/* 0x020D12B0 */
void func_arm9_020D12B0(s32 sub)
{
    if (sub != 0) {
        func_ov00_02203E20();
        return;
    }
    func_ov00_02203E60();
}

/* 0x020D12CC: the whole part of two numbers in 16.16 */
void func_arm9_020D12CC(s32 sub, s16 *x, s16 *y, void *a, void *b)
{
    s16 xFixed[2];
    s16 yFixed[2];

    if (sub != 0) {
        sub_0207ed64(xFixed, yFixed, a, b);
    } else {
        sub_0207edac(xFixed, yFixed, a, b);
    }
    *x = xFixed[1];
    *y = yFixed[1];
}

/* 0x020D131C */
void func_arm9_020D131C(s32 sub, s16 x, s16 y, s32 v)
{
    if (sub != 0) {
        func_ov00_02203818(x, y, v);
    } else {
        func_ov00_022039EC(x, y, v);
    }
}

/* 0x020D1348 */
Rect16 func_arm9_020D1348(s32 sub, s32 i)
{
    if (sub != 0) {
        return sub_0202b618(i);
    }
    return sub_0202b6e8(i);
}

/* 0x020D13CC */
s32 func_arm9_020D13CC(s32 sub, u16 a, s16 x, s16 y)
{
    if (sub != 0) {
        return sub_0202c044(a, x, y);
    }
    return sub_0202c064(a, x, y);
}

/* 0x020D13F8 */
void func_arm9_020D13F8(s32 sub, void *o, s32 c, u16 d, u16 e)
{
    if (sub != 0) {
        sub_0207f158(o, c, d, e);
        return;
    }
    sub_0207f194(o, c, d, e);
}
