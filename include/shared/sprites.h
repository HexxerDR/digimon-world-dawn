/* Sprites, groups of sprites, the queued sprites and the big pictures of the battle. */
#ifndef SHARED_SPRITES_H
#define SHARED_SPRITES_H
#include "types.h"
#include "shared/common.h"

/* ---- constants ---- */

/* Flags of a sprite, for Sprite_SetFlagsMain, Sprite_AddFlagsMain, Sprite_ClearFlagsMain and their Sub partners */
enum {
    SPRITE_IN_USE = 1,          /* set by the functions that make a sprite */
    SPRITE_HIDDEN = 0x10,       /* not drawn, the animation stands still */
    SPRITE_TRANSLUCENT = 0x20,  /* drawn in the hardware's translucent mode */
    SPRITE_INVISIBLE = 0x40     /* not drawn, the animation goes on */
};

/* Numbers of sprites, for each screen. Sprite_CreateMain and Sprite_CreateSub give out only the first 0x80, the last three are for
 * callers of Sprite_CreateAtMain and Sprite_CreateAtSub */
enum {
    MAX_SPRITES = 0x83,
    FREE_SPRITES = 0x80
};

/* Rounds of an animation (Sprite_SetAnimMain and others, Movie_Play) */
enum {
    ANIM_FOREVER = -1
};

/* The paletteRow parameter of Sprite_CreateMain and the others, for images of 16 colours */
enum {
    SPRITE_KEEP_PALETTE = 0xffff    /* do not load the image's colours, the palette is there already */
};

/* Groups of sprites that a script moves (SpriteGroup_...). Commands of the script; behind each its operands. A sprite is given by its
 * place in the group. */
enum {
    SPRITE_CMD_NOTHING = 0,
    SPRITE_CMD_LABEL = 1,           /* number */
    SPRITE_CMD_STOP = 2,
    SPRITE_CMD_SHOW = 3,            /* sprite or -1 = all; 0 = hide, else show */
    SPRITE_CMD_MOVE_X = 4,          /* sprite, x, MOVE_..., frames to wait */
    SPRITE_CMD_MOVE_Y = 5,          /* sprite, y, MOVE_..., frames to wait */
    SPRITE_CMD_SCALE_X = 6,         /* sprite, percent, MOVE_... */
    SPRITE_CMD_SCALE_Y = 7,         /* sprite, percent, MOVE_... */
    SPRITE_CMD_IF = 8,              /* SPRITE_IF_..., variable, value */
    SPRITE_CMD_ELSE = 9,
    SPRITE_CMD_ELSE_IF = 10,        /* as SPRITE_CMD_IF */
    SPRITE_CMD_END_IF = 11,
    SPRITE_CMD_GET_ANIM = 12,       /* variable, sprite */
    SPRITE_CMD_SET_ANIM = 13,       /* sprite, animation, rounds, animation after it (0 = none), its rounds */
    SPRITE_CMD_SET_ORDER = 14,      /* sprite, order */
    SPRITE_CMD_END = 15             /* end of the whole script */
};

/* How the variable is compared with the value */
enum {
    SPRITE_IF_EQUAL = 0,
    SPRITE_IF_NOT_EQUAL = 1,
    SPRITE_IF_NOT_ABOVE = 2,
    SPRITE_IF_BELOW = 3,
    SPRITE_IF_NOT_BELOW = 4,
    SPRITE_IF_ABOVE = 5
};

/* How a sprite of a group gets to its new place or scale */
enum {
    MOVE_DONE = -1,
    MOVE_AT_ONCE = 0,
    MOVE_HALFWAY = 1,               /* half of the way in every frame */
    MOVE_STEPS_OF_1 = 2,
    MOVE_STEPS_OF_2 = 3,
    MOVE_STEPS_OF_4 = 4,
    MOVE_STEPS_OF_8 = 5,
    MOVE_STEPS_OF_16 = 6,
    MOVE_STEPS_OF_32 = 7
};

/* Third parameter of SpriteGroup_IsBusy: what it asks for */
enum {
    GROUP_BUSY_HIDDEN = 1,          /* a hidden sprite counts as busy */
    GROUP_BUSY_X = 2,
    GROUP_BUSY_Y = 4,
    GROUP_BUSY_ANIM = 8             /* as the function is written, an animation that is over counts as busy too */
};

enum {
    GROUP_SCREEN_MAIN = 0,
    GROUP_SCREEN_SUB = 1
};

/* Last parameter of the BattleSprite_ functions: the screen. They ask only for 0 or not 0 */
enum {
    BATTLE_SPRITE_MAIN = 0,
    BATTLE_SPRITE_SUB = 0x40
};

/* Pictures (Sprite_Create.. and Window_AddSprite) */
enum {
    IMAGE_FAMILY_ICON = 0x93,       /* stages, families and states */
    IMAGE_SCROLL_KNOB = 0x15c,      /* the sign beside a list that shows the place */
    IMAGE_MARK = 0x15f,             /* on both sides of the chosen line */
    IMAGE_ARROW_UP = 0x161,
    IMAGE_ARROW_DOWN = 0x162,
    IMAGE_VALUE_ARROW = 0x166,      /* at a value that has changed: red up, blue down */
    IMAGE_BUTTON_HINTS = 0x16d,     /* Back and Confirm at the lower left edge; animation 1 shows both bright, 2 only Back */
    IMAGE_BACK = 0x16e,             /* button "Back" */
    IMAGE_CONFIRM = 0x16f,          /* button "Confirm", a tap does the same as A */
    IMAGE_END = 0x170,              /* button "End" */
    IMAGE_TITLE_STATS = 0x181,      /* titles of the screens in the lower right corner: "Stats", */
    IMAGE_TITLE_TRAITS = 0x182,     /* "Traits" */
    IMAGE_TITLE_MOVES = 0x183,      /* and "Technique" */
    IMAGE_TITLE_DIGIMON = 0x1e5,    /* "Digimon", at the upper edge of the sub screen */
    IMAGE_HP_LABELS = 0x1ed,        /* the labels HP, MP and Lv with the beds of the gauges */
    IMAGE_LEVEL = 0x1ef,            /* "LV" */
    IMAGE_VALUE_LABELS = 0x1f3,     /* Attack, Defense, Spirit, Speed, Aptitude; animation 0: status panel, 1: profile panel */
    IMAGE_LIST_TITLE = 0x1f6,       /* animation 0: traits, 1: equipment */
    IMAGE_ROUND_BUTTON = 0x1f9,
    IMAGE_EXP_TITLES = 0x1fa,       /* "Total S.EXP", "Until Next LV", "Growth Limit LV" */
    IMAGE_EQUIP_KIND = 0x200,       /* animations: Equip_GetIconAnim */
    IMAGE_BAG_ITEM = 0x201,         /* animation 0: item, 1: key item */
    IMAGE_TAB_NUMBER = 0x241,       /* "Digimon No." */
    IMAGE_TAB_NAME = 0x242,
    IMAGE_TAB_FAMILY = 0x243,       /* "Species" */
    IMAGE_TAB_SCAN = 0x244,
    IMAGE_DIAL_ARROWS = 0x245,      /* L and R */
    IMAGE_SORT_LINE = 0x246,        /* "SORT" and a line to the list; animation 0 short, 1 drawn out */
    IMAGE_GROUND = 0x247,           /* the circle below the picture of a species */
    IMAGE_TRAINING_PEN = 0x25b      /* the sign "Training Pen" */
};

/* ---- types ---- */

/* Entry of the tables that SpriteGroup_Create takes, one for each sprite of the group */
typedef struct SpriteEntry {
    u16 image;      /* 0x00: IMAGE_... */
    s16 x;
    s16 y;
    u8 palette;     /* 0x06: is added to the third argument of SpriteGroup_Create */
    u8 paletteRow;
    u8 order;       /* among the sprites */
    u8 priority;    /* against the backgrounds */
    s16 anim;       /* below 0 = none */
    s16 rounds;     /* ANIM_FOREVER */
    u16 unreadE;
} SpriteEntry; /* 0x10 */

/* ---- functions, by the file that defines them ---- */

/* graphics/queued_sprites.c */
void QueuedSprite_UpdateAll(void);
void QueuedSprite_InitAll(void);
/* id: a number that the caller chooses, by which it finds the sprite again; index: place in the list */
s32 QueuedSprite_Create(u16 image, s16 x, s16 y, u16 palette, u16 paletteRow, long id);
s32 QueuedSprite_CreateNow(u16 image, s16 x, s16 y, u16 palette, u16 paletteRow, s32 id);
s32 QueuedSprite_Delete(s32 id);
s32 QueuedSprite_IsCreated(s32 id);
void *QueuedSprite_Find(s32 id); /* record of 0x2c bytes or 0 */
void *QueuedSprite_GetEntry(s32 index);
void QueuedSprite_Show(s32 id);
void QueuedSprite_ShowEntry(s32 index);
void QueuedSprite_Hide(s32 id);
void QueuedSprite_SetPos(s32 id, s16 x, s16 y);
void QueuedSprite_Move(s32 deleteAtEnd, s32 id, Split32 x, Split32 y, u16 frames, u16 wait);
void QueuedSprite_SetPalette(s32 id, u16 palette, u16 paletteRow);
void QueuedSprite_SetPriority(s32 id, u8 priority);
void QueuedSprite_SetEntryPriority(s32 index, u8 priority);
void QueuedSprite_SetOrder(s32 id, u8 order);
void QueuedSprite_SetEntryOrder(s32 index, u8 order);
u16 QueuedSprite_GetAnim(s32 id);
void QueuedSprite_SetAnim(s32 id, u16 anim);
void QueuedSprite_SetEntryAnim(s32 index, u16 anim);

/* graphics/sprites.c */
void Sprite_InitAll(void);
/* image: IMAGE_...; paletteRow: where the image's colours begin in the palette, or SPRITE_KEEP_PALETTE. They return the number of the sprite, -1 = none */
void Sprite_CreateAtMain(s32 image, s32 x, s32 y, s32 palette, u16 paletteRow, s32 index);
void Sprite_CreateAtSub(s32 image, s32 x, s32 y, s32 palette, u16 paletteRow, s32 index);
s32 Sprite_CreateMain(u16 image, s32 x, s32 y, u16 palette, u16 paletteRow);
s32 Sprite_CreateSub(u16 image, s32 x, s32 y, s32 palette, u16 paletteRow);
void Sprite_DeleteAllMain(void);
void Sprite_DeleteAllSub(void);
void Sprite_DeleteMain(s32 index);
void Sprite_DeleteSub(s32 index);
void Sprite_CopyPaletteMain(s32 index, s32 palette);
void Sprite_CopyPaletteSub(u16 index, s32 palette);
/* rounds: ANIM_FOREVER or how often */
void Sprite_SetAnimMain(s32 index, s32 anim, s32 rounds);
void Sprite_SetAnimSub(s32 index, s32 anim, s32 rounds);
u8 Sprite_GetAnimMain(s32 index);
u8 Sprite_GetAnimSub(s32 index);
void Sprite_RestartAnimMain(s32 index, s16 rounds);
void Sprite_RestartAnimSub(s32 index, s16 rounds);
/* flags, mask: SPRITE_... */
void Sprite_SetFlagsMain(s32 index, u16 flags);
void Sprite_SetFlagsSub(s32 index, u16 flags);
void Sprite_AddFlagsMain(s32 index, u16 mask);
void Sprite_AddFlagsSub(s32 index, u16 mask);
void Sprite_ClearFlagsMain(s32 index, u16 mask);
void Sprite_ClearFlagsSub(s32 index, u16 mask);
void *Sprite_GetMain(s32 index); /* record of 0x58 bytes (Sprite in sprites.c) or 0 */
void *Sprite_GetSub(s32 index);
void *Sprite_SetPosMain(s32 index, s32 x, s32 y);
void *Sprite_SetPosSub(s32 index, s32 x, s32 y);
void *Sprite_SetScaleMain(s32 index, Fx32 x, Fx32 y);
void Sprite_SetPriorityMain(s32 index, u16 priority);
void Sprite_SetPrioritySub(s32 index, u16 priority);
void Sprite_SetAllPrioritiesMain(u16 priority);
void Sprite_SetAllPrioritiesSub(u16 priority);
void Sprite_SetOrderMain(s32 index, u16 order);
void Sprite_SetOrderSub(s32 index, u16 order);
s32 Sprite_IsAnimDoneMain(s32 index);
s32 Sprite_IsAnimDoneSub(s32 index);
void Sprite_SetTranslucentMain(s32 index);
void Sprite_SetTranslucentSub(s32 index);
void Sprite_ClearTranslucentMain(s32 index);
void Sprite_ClearTranslucentSub(s32 index);

/* graphics/sprite_groups.c */
void SpriteGroup_StartTask(void);
/* table: SpriteEntry; screen: GROUP_SCREEN_...; track: place of the sprite in the group; what: GROUP_BUSY_...; mode: MOVE_... */
s32 SpriteGroup_Create(void *table, s32 count, s32 base, s32 screen);
s32 SpriteGroup_SetScript(s32 group, void *script); /* SPRITE_CMD_... */
s32 SpriteGroup_Delete(s32 group);
s32 SpriteGroup_RunLabel(s32 group, s32 label);
s32 SpriteGroup_SetVar(s32 group, s32 var, s32 value);
s32 SpriteGroup_GetSprite(s32 group, s32 track);
s32 SpriteGroup_IsBusy(s32 group, s32 track, u32 what);
s32 SpriteGroup_FindAt(s32 group, s32 track, s32 x, s32 y);
void SpriteGroup_SetAnim(s32 group, s32 track, s32 anim, s32 rounds);
void SpriteGroup_Show(s32 group, s32 track);
void SpriteGroup_Hide(s32 group, s32 track);
void SpriteGroup_MoveX(s32 group, s32 track, s32 x, s32 mode);
void SpriteGroup_MoveY(s32 group, s32 track, s32 y, s32 mode);
/* The same functions for both screens; main: 1 = main screen, 0 = sub screen */
s32 Sprite_Create(s32 main, u16 image, s32 x, s32 y, u16 palette, u16 paletteRow);
void Sprite_Delete(s32 main, s32 sprite);
void Sprite_SetAnim(s32 main, s32 sprite, s16 anim, s16 rounds);
void Sprite_SetFlags(s32 main, s32 sprite, u16 flags);
void Sprite_ClearFlags(s32 main, s32 sprite, u16 flags);
void *Sprite_Get(s32 main, s32 sprite);
void Sprite_SetPos(s32 main, s32 sprite, u16 x, u16 y);
void Sprite_SetPriority(s32 main, s32 sprite, u16 priority);
void Sprite_SetOrder(s32 main, s32 sprite, u16 order);
s32 Character_Create(s32 main, u16 kind, s16 x, s16 y, u16 palette);
void Character_Remove(s32 main, s32 slot);
void Character_SetFlags(s32 main, s32 slot, s32 flags);
void *Character_Get(s32 main, s32 slot);
void Character_SetOrder(s32 main, s32 slot, u16 order);
void Character_SetMapPriority(s32 main, s32 slot, u16 place);
void Character_Wander(s32 main, s32 slot, s32 width, s32 height);
void Character_StopWander(s32 main, s32 slot);
void Character_ResumeWander(s32 main, s32 slot);
void Character_TurnOff(s32 main, s32 slot);
void Character_ActionOff(s32 main, s32 slot);
s32 Map_IsScrollDone(s32 main);
void Map_StopScroll(s32 main);
void Map_GetScroll(s32 main, s16 *x, s16 *y, void *width, void *height); /* width, height: a halfword each, or 0 */
void Map_ScrollTo(s32 main, s16 x, s16 y, s32 speed);
Rect16 Character_GetBox(s32 main, s32 slot);
void Background_Load(s32 main, void *graphics, s32 graphic, u16 layer, u16 palette);

/* graphics/battle_sprites.c */
/* screen: BATTLE_SPRITE_MAIN or BATTLE_SPRITE_SUB; slot: 0 to 4 */
void BattleSprite_Init(void);
void BattleSprite_Start(s32 tilesMain, s32 tilesSub);
void BattleSprite_Create(u16 kind, s32 x, s32 y, u16 palette, u32 slot, s32 column, u8 inStep, u8 withShadow, s32 screen);
void BattleSprite_CreateLater(u16 kind, s32 x, s32 y, s16 palette, u32 slot, u16 column, u8 inStep, u8 withShadow, u32 delay, u16 taskPriority, u8 show, u8 screen);
void BattleSprite_DeleteAll(s32 screen);
void BattleSprite_End(void);
void BattleSprite_Delete(u32 slot, s32 screen);
void BattleSprite_AddFlags(u32 slot, u32 flags, s32 screen);
void BattleSprite_ClearFlags(u32 slot, u32 flags, s32 screen);
void *BattleSprite_Get(u32 slot, s32 screen);
void BattleSprite_SetAnim(u32 slot, u16 anim, s16 rounds, s32 screen);
void BattleSprite_SetTranslucent(u32 slot, s32 on, s32 screen);
void BattleSprite_GetAttackPoint(u16 column, s16 *x, s16 *y);
void BattleSprite_GetHitPoint(u16 column, s16 *x, s16 *y);
s32 BattleSprite_FindHitPoint(u16 column, s16 *x, s16 *y);
void BattleSprite_SetPriority(u32 slot, u16 priority, s32 screen);
void BattleSprite_SetAllPriorities(u16 priority, s32 screen);
s32 BattleSprite_IsAnimDone(u32 slot, s32 screen);

/* graphics/effect_scripts.c */
void EffectScript_Init(void);
void EffectScript_Play(u16 id);
u8 EffectScript_IsDone(void);
void EffectSprite_Init(void);
void EffectSprite_Start(void);
void EffectSprite_End(void);

#endif
