/* The state of a running battle, its records, and the functions of battle_action.c and enemy_ai.c, which work on it. Only the files of the
 * battle use it. */
#ifndef SHARED_BATTLE_WORK_H
#define SHARED_BATTLE_WORK_H
#include "types.h"
#include "shared/common.h"
#include "shared/save_data.h"

/* ---- constants ---- */

/* Position masks (BattleUnit.position, BattleCmd.targets): POSITION_FIRST >> column */
enum {
    BATTLE_COLUMNS = 5,
    POSITION_FIRST = 0x10,
    POSITION_LAST = 1,
    POSITION_ALL = 0x1f,
    TARGET_OWN_SIDE = 0x40,         /* in BattleCmd.targets: the side of the unit that acts */
    TARGETING_MOVABLE = 0x80        /* in BattleMoveSlot.targeting: the range can be shifted (MoveTargeting.fixed is 0) */
};

/* Battle.units: the first six are the player's, the others the enemies or the other player's */
enum {
    BATTLE_LAST_OWN = 5,
    BATTLE_FIRST_ENEMY = 6,
    BATTLE_LAST_ENEMY = 11,
    BATTLE_UNITS = 12
};

/* BattleCmd.move and BattleResult.move: number of a move, or COMMAND_ITEM + number of an item, or one of these. The words are the
 * messages that the battle shows */
enum {
    COMMAND_ITEM = 0x8000,
    COMMAND_GUARD = 0xfff7,         /* "Hunkering down!" */
    COMMAND_BOSS_CHANGE = 0xfff8,   /* "AT Change!", see Battle_GetBossChange */
    COMMAND_SURRENDER = 0xfff9,     /* "Surrendered!", wireless battles */
    COMMAND_CONFUSED = 0xfffa,      /* "It's day dreaming!"; this and the next four do nothing */
    COMMAND_PARALYZED = 0xfffb,     /* "Paralyzed!" */
    COMMAND_ASLEEP = 0xfffc,        /* "Sleeping!" */
    COMMAND_DISOBEYS = 0xfffd,      /* "It's looking elsewhere!" */
    COMMAND_WILD = 0xfffe,          /* "It's going wild!"; nothing in the ROM gives this command */
    COMMAND_FLEE = 0xffff
};

/* UnitCore.stats: the rows behind STAT_SPEED, and the three columns */
enum {
    STAT_ACCURACY = 4,
    STAT_EVADE = 5,
    STAT_RESIST = 6,                /* plus ELEMENT_..., 500 = neutral */
    STAT_ROWS = 14,
    STAT_BASE = 0,                  /* with traits and equipment */
    STAT_BUFF = 1,                  /* from a buff, BUFF_... */
    STAT_FORMATION = 2              /* from the traits of the neighbours in the formation */
};

/* UnitCore.ailment, BattleHit.ailment and .cured: AILMENT_..., with AILMENT_DEATH = the unit has fallen; or this */
enum {
    AILMENT_NONE = 0xff
};

/* MoveRow.kind */
enum {
    MOVE_ATTACK = 0,
    MOVE_STATUS = 1,                /* buffs and ailments */
    MOVE_SUPPORT = 2                /* heals; the only kind that works outside a battle */
};

/* MoveRow.effects[].type. Value above 0 raises, below 0 lowers. */
enum {
    MOVE_EFFECT_POWER = 1,          /* value = power of an attack */
    MOVE_EFFECT_DRAIN_HP = 2,       /* value = percent of the damage */
    MOVE_EFFECT_DRAIN_MP = 3,
    MOVE_EFFECT_RESIST_OWN = 4,     /* resistance to the element of the move */
    MOVE_EFFECT_ATTACK = 5,
    MOVE_EFFECT_DEFENSE = 6,
    MOVE_EFFECT_SPIRIT = 7,
    MOVE_EFFECT_SPEED = 8,
    MOVE_EFFECT_COUNTER = 9,        /* value = percent of the damage that goes back */
    MOVE_EFFECT_DEATH = 0xa,        /* ailments: value = chance out of 1000 */
    MOVE_EFFECT_CONFUSION = 0xb,
    MOVE_EFFECT_POISON = 0xc,
    MOVE_EFFECT_PARALYSIS = 0xd,
    MOVE_EFFECT_SLEEP = 0xe,
    MOVE_EFFECT_RESIST_ALL = 0xf,
    MOVE_EFFECT_HEAL_HP = 0x10,
    MOVE_EFFECT_GIVE_MP = 0x11,
    MOVE_EFFECT_REVIVE = 0x12,
    MOVE_EFFECT_CURE_POISON = 0x13,
    MOVE_EFFECT_CURE_ALL = 0x14,
    MOVE_EFFECT_RESIST_HOLY = 0x15, /* resistances: not in the order of ELEMENT_... */
    MOVE_EFFECT_RESIST_FIRE = 0x16,
    MOVE_EFFECT_RESIST_WATER = 0x17,
    MOVE_EFFECT_RESIST_WIND = 0x18,
    MOVE_EFFECT_RESIST_DARK = 0x19,
    MOVE_EFFECT_RESIST_EARTH = 0x1a,
    MOVE_EFFECT_RESIST_STEEL = 0x1b,
    MOVE_EFFECT_RESIST_THUNDER = 0x1c
};

/* UnitCore.buff and BattleHit.buff: even = raised, odd = lowered. A unit has only one at a time. */
enum {
    BUFF_ATTACK_UP = 0,
    BUFF_ATTACK_DOWN = 1,
    BUFF_DEFENSE_UP = 2,
    BUFF_DEFENSE_DOWN = 3,
    BUFF_SPIRIT_UP = 4,
    BUFF_SPIRIT_DOWN = 5,
    BUFF_SPEED_UP = 6,
    BUFF_SPEED_DOWN = 7,
    BUFF_RESIST_DARK_UP = 8,
    BUFF_RESIST_DARK_DOWN = 9,
    BUFF_RESIST_HOLY_UP = 0xa,
    BUFF_RESIST_HOLY_DOWN = 0xb,
    BUFF_RESIST_STEEL_UP = 0xc,
    BUFF_RESIST_STEEL_DOWN = 0xd,
    BUFF_RESIST_FIRE_UP = 0xe,
    BUFF_RESIST_FIRE_DOWN = 0xf,
    BUFF_RESIST_THUNDER_UP = 0x10,
    BUFF_RESIST_THUNDER_DOWN = 0x11,
    BUFF_RESIST_WATER_UP = 0x12,
    BUFF_RESIST_WATER_DOWN = 0x13,
    BUFF_RESIST_WIND_UP = 0x14,
    BUFF_RESIST_WIND_DOWN = 0x15,
    BUFF_RESIST_EARTH_UP = 0x16,
    BUFF_RESIST_EARTH_DOWN = 0x17,
    BUFF_RESIST_ALL_UP = 0x18,
    BUFF_RESIST_ALL_DOWN = 0x19,
    BUFF_COUNTER = 0x1a,            /* half of the hits send a part of the damage back */
    BUFF_NONE = 0xff
};

/* BattleHit.result */
enum {
    HIT_NORMAL = 0,
    HIT_CRITICAL = 1,
    HIT_MISSED = 2,
    HIT_HEALED = 3,                 /* HP, MP or the end of an ailment */
    HIT_NO_EFFECT = 4,
    HIT_STATUS = 5,                 /* a buff or an ailment took hold */
    HIT_STATUS_FAILED = 6,
    HIT_ESCAPED = 7,
    HIT_ESCAPE_FAILED = 8,
    HIT_NONE = 0xff
};

/* Answer of Battle_GetBossChange, bits */
enum {
    BOSS_CHANGE_RESISTANCES = 1,    /* the eight resistances change places */
    BOSS_CHANGE_ATTACK = 2,         /* 10 % more */
    BOSS_CHANGE_DEFENSE = 4,
    BOSS_CHANGE_SPIRIT = 8
};

/* ItemRow.kind: what an item does. 10, 11 and 13 are not known */
enum {
    ITEM_KIND_NONE = 0,
    ITEM_KIND_HP = 1,
    ITEM_KIND_MP = 2,
    ITEM_KIND_CURE_CONFUSION = 3,
    ITEM_KIND_REVIVE = 4,
    ITEM_KIND_CURE_PARALYSIS = 5,
    ITEM_KIND_CURE_POISON = 6,
    ITEM_KIND_CURE_SLEEP = 7,
    ITEM_KIND_CURE_ALL_AND_HP = 8,
    ITEM_KIND_FULL = 9,             /* ailments, HP and MP. What follows does nothing to a Digimon */
    ITEM_KIND_GATE_DISK = 12,       /* "One use disk that opens a gate from dungeon to CITY.": ends the whole menu */
    ITEM_KIND_EMPTY_SHELL = 14      /* "The empty shell of a hatched DigiEgg. It has no use." */
};

/* ---- types ---- */

/* A written text: Text of windows.c */
typedef struct BattleText {
    u32 flags; /* 0x00 */
    u16 bg; /* 0x04 */
    u16 palette; /* 0x06 */
    u8 color[2];
    u16 tile; /* 0x0a */
    u16 font; /* 0x0c */
    u8 spacingAndWidth[4];
    s16 width; /* 0x12 */
    s16 height; /* 0x14 */
    u8 place[6];
    u32 buffer; /* 0x1c */
    u32 map; /* 0x20 */
    u16 priority; /* 0x24 */
    s16 objPriority; /* 0x26 */
} BattleText; /* 0x28 */

/* A bar with a value: Gauge of windows.c */
typedef struct BattleGauge {
    u8 kind; /* 0x00 */
    u8 bg; /* 0x01 */
    u16 tile; /* 0x02 */
    u8 palette; /* 0x04 */
    u8 backColor; /* 0x05 */
    u8 width; /* 0x06 */
    u8 pad7;
    s32 value; /* 0x08 */
    s32 value2; /* 0x0c */
    s32 max; /* 0x10 */
    u16 objPriority; /* 0x14 */
    u16 priority; /* 0x16 */
    s16 x; /* 0x18 */
    s16 y; /* 0x1a */
    u8 oamAndBuffer[0x88];
} BattleGauge; /* 0xa4 */

/* What a file of a picture unpacks to. Three kinds share this type: colours (data), tiles (charSize, charData), screen (width,
   height, and the map from data on) */
typedef struct LayerFile {
    u16 width; /* 0x00: in pixels */
    u16 height; /* 0x02 */
    u8 pad4[8];
    void *data; /* 0x0c */
    s32 charSize; /* 0x10 */
    s32 charData; /* 0x14 */
} LayerFile;

typedef struct ColorPair {
    u16 a;
    u16 b;
} ColorPair;

/* Picture for a background. BattleLayer_Load fills res and out, BattleLayer_Release frees res */
typedef struct BattleLayer {
    void *res[3]; /* 0x000: the three files of the picture: colours, tiles, screen; out = what they unpack to */
    LayerFile *out[3]; /* 0x00c */
    ColorPair colors[0x80]; /* 0x018 */
    u16 tile; /* 0x218: first tile, from Video_LoadCharsMain or Video_LoadCharsSub */
    u16 pad21A;
} BattleLayer; /* 0x21c */

typedef struct BgPos {
    Split32 x;
    Split32 y;
} BgPos;

/* BG scroll animation, handled by BattleScript_UpdateLayers */
typedef struct BgScrollAnim {
    s16 count; /* 0x00: steps left */
    s16 delay; /* 0x02 */
    Split32 dx; /* 0x04: BattleScript_Run writes the halves, BattleScript_UpdateLayers adds the word */
    Split32 dy; /* 0x08 */
} BgScrollAnim;

/* A unit whose colours flash, handled by BattleScript_UpdateFlashes */
typedef struct BattleFlash {
    s8 id; /* 0x00: the unit, -1 = free */
    u8 timer; /* 0x01: frames left */
    u16 color; /* 0x02: to which the colours go */
} BattleFlash;

/* A number or word that rises over a unit, handled by BattleScript_UpdateNumbers */
typedef struct RisingNumber {
    s8 id; /* 0x00: the unit, -1 = free */
    u8 slow; /* 0x01 */
    u8 timer; /* 0x02 */
    u8 pad3;
    u16 sprite; /* 0x04: the first one, from BattleNumber_Create */
    u8 pad6[2];
    Split32 x; /* 0x08 */
    Split32 y; /* 0x0c */
} RisingNumber;

/* Shake of a unit's sprite, handled by BattleScript_UpdateShakes */
typedef struct BattleShake {
    s8 id; /* 0x00: -1 = free, bit 7 = hidden, low 7 = unit */
    u8 timer; /* 0x01 */
    u8 unusedShift[2]; /* only written */
    Split32 x; /* 0x04: where the panel or picture stood before */
    Split32 y; /* 0x08 */
    s32 padC;
    Split32 iconX; /* 0x10: the same for the icon on the sub screen */
    Split32 iconY; /* 0x14 */
    s8 lastShift; /* 0x18 */
    u8 pad19[3];
    u32 pictureX; /* 0x1c */
    u32 pictureY; /* 0x20 */
} BattleShake;

/* HP gauge over an enemy while a target is chosen */
typedef struct TargetGauge {
    u8 active; /* 0x00 */
    u8 enemy; /* 0x01: number of the gauge; its sprite is 0x2c + enemy */
    u8 width; /* 0x02: in tiles */
    u8 pad3;
    BattleGauge gauge; /* 0x04 */
} TargetGauge;

/* One of the three panels on the sub screen with the values of the own front */
typedef struct FrontPanel {
    u8 flags; /* 0x000: FRONT_PANEL_... of battle.c */
    s8 unit; /* 0x001 */
    u8 pad2[2];
    s32 frameSprite; /* 0x004: queued sprites */
    s32 iconSprite; /* 0x008: family or ailment */
    BattleText texts[4]; /* 0x00c: name, HP, MP, level */
    BattleGauge hp; /* 0x0ac */
    BattleGauge mp; /* 0x150 */
    s16 x; /* 0x1f4: in pixels */
    s16 y; /* 0x1f6 */
} FrontPanel;

/* So many items of one kind; id NO_ITEM = end of the list */
typedef struct BattleItem {
    u16 id; /* 0x00 */
    u8 count; /* 0x02 */
    u8 pad3;
} BattleItem;

/* Entry of the ring of turns */
typedef struct BattleTurn {
    s8 unit; /* 0x00 */
    u8 pad1[3];
    u32 time; /* 0x04: UnitCore.turnCounter of the unit when it was drawn */
} BattleTurn;

/* What a unit is to do. Up to five picks: a move of several hits can have another target for each */
typedef struct BattleCmd {
    s8 unit; /* 0x00: index of the unit */
    u8 targets[5]; /* 0x01: position masks, with TARGET_OWN_SIDE; 0 = end */
    u16 move; /* 0x06: number of a move, COMMAND_ITEM + item, or COMMAND_... */
    u8 newPositions[3]; /* 0x08: [0] = columns that the own side has taken since the last command, for the partner of a wireless battle; [1] and [2] have no reader */
    u8 guardPositions; /* 0x0b: COMMAND_GUARD: mask of the columns */
    u8 padC[2]; /* no use */
} BattleCmd; /* 0x0e */

/* What one move or item does to one unit; a move with a side effect fills two of them for the same unit */
typedef struct BattleHit {
    s8 slot; /* 0x00: the unit, -1 = unused */
    u8 result; /* 0x01: HIT_... */
    s16 hpDelta; /* 0x02 */
    s16 mpDelta; /* 0x04 */
    u8 ailment; /* 0x06: the unit gets it; AILMENT_NONE */
    u8 ailmentTurns; /* 0x07 */
    s16 poisonDamage; /* 0x08: below 0 */
    u8 cured; /* 0x0a: the ailment that goes away; AILMENT_NONE */
    u8 buff; /* 0x0b: BUFF_... */
    s16 buffValue; /* 0x0c: goes into stats[..][STAT_BUFF]; BUFF_COUNTER: percent */
    s16 mpHealed; /* 0x0e: not 0 = is added in place of mpDelta */
    s16 mpLost; /* 0x10: taken from the MP when the hit is shown; only ever set to 0 */
    u8 buffTurns; /* 0x12 */
    u8 pad13;
} BattleHit;

/* What came of a command, written by Battle_ResolveAction for the display. First index: the pick */
typedef struct BattleResult {
    s8 unit; /* 0x00 */
    u8 pad1;
    u16 move; /* 0x02 */
    u8 targets[5]; /* 0x04 */
    u8 pad9;
    s16 hpDrain[5]; /* 0x0a: what the attacker gets */
    s16 mpDrain[5]; /* 0x14 */
    s16 counterDamage[5]; /* 0x1e: what the attacker loses, below 0 */
    s8 counterUnits[5][6]; /* 0x28: the units that hit back, -1 = none */
    BattleHit hits[5][12]; /* 0x46 */
} BattleResult;

/* An enemy whose picture disappears or comes back */
typedef struct EnemyFade {
    s8 id; /* 0x00: the number of its picture (counts only the enemies that are there), -1 = free */
    u8 fade; /* 0x01: palette effect */
    u8 pad2; /* 0x02 */
    u8 timer; /* 0x03 */
} EnemyFade;

typedef struct BattleMoveSlot {
    s16 id; /* 0x00: -1 = empty */
    u8 noMp; /* 0x02: 1 = the unit has too few MP for it */
    u8 pad3;
    u16 targeting; /* 0x04: position mask, TARGET_OWN_SIDE, TARGETING_MOVABLE */
} BattleMoveSlot;

/* The values of a unit in the battle. The offsets in the comments count from the start of the unit */
typedef struct UnitCore {
    s32 species; /* 0x08 */
    u8 flags; /* 0x0c: bit 0 = it has fallen once and lost friendship */
    u8 family;
    u8 level; /* 0x0e */
    u8 critBonus; /* 0x0f: percent */
    s16 flatDamage; /* 0x10: added to each hit of an attack */
    u8 padA[2];
    s32 hp; /* 0x14 */
    s32 maxHp; /* 0x18 */
    s32 mp; /* 0x1c */
    s32 maxMp; /* 0x20 */
    BattleMoveSlot moves[7]; /* 0x24 */
    s16 traits[4]; /* 0x4e: -1 = empty */
    u8 pad4E[2];
    s32 turnWait; /* 0x58: time from one turn to the next, 200000 / speed */
    s32 turnCounter; /* 0x5c: the unit with the smallest acts next, then its turnWait is added */
    u8 ailment; /* 0x60: AILMENT_...; AILMENT_DEATH = it has fallen */
    u8 ailmentTurns; /* 0x61 */
    s16 poisonDamage; /* 0x62: HP per turn, below 0 */
    u8 buff; /* 0x64: BUFF_...; a unit has only one at a time */
    u8 buffTurns; /* 0x65 */
    s16 buffValue; /* 0x66 */
    s16 stats[14][3]; /* 0x68: rows STAT_..., from STAT_RESIST on the elements; columns STAT_BASE, STAT_BUFF, STAT_FORMATION */
    u16 ailmentResist[6]; /* 0xbc: by AILMENT_... */
    u16 friendship; /* 0xc8 */
    u8 padC2[2];
    u8 unusedC4; /* 0xcc: no reader */
    u8 padC5[3];
    s32 shownHp; /* 0xd0: the HP that the player has seen so far; lowered when a hit is shown, not when it is worked out */
    s32 elements; /* 0xd4 */
} UnitCore;

/* One place of the battle: 0 to 5 = own side, 6 to 11 = enemies */
typedef struct BattleUnit {
    s8 slot; /* 0x00: own index, -1 = empty */
    u8 position; /* 0x01: one bit, POSITION_FIRST >> column */
    u8 pad2[2];
    s32 id; /* 0x04: id of the Digimon, or species of the enemy */
    UnitCore core; /* 0x08 */
} BattleUnit;

typedef struct BattleLevelUp {
    s16 hp;
    s16 mp;
    s16 attack;
    s16 defense;
    s16 spirit;
    s16 speed;
} BattleLevelUp;

/* A sound that is played after so many frames */
typedef struct BattleSound {
    s16 sound; /* 0x00: -1 = free */
    u16 delay; /* 0x02 */
} BattleSound;

typedef struct UnusedPair {
    s32 first; /* only set to -1 by Battle_Init, so nothing shows what it was for */
    s32 second; /* no use */
} UnusedPair;

/* What the trait of a neighbour in the formation adds */
typedef struct NeighborBonus {
    u8 effect; /* 0x00: TRAIT_ATTACK to TRAIT_SPEED, 0 = none */
    u8 value; /* 0x01 */
} NeighborBonus;

/* Window "Yes" or "No" that opens and closes */
typedef struct YesNoWindow {
    u8 window; /* 0x00: from Window_Create */
    u8 mode; /* 0x01: 1 = opens, 2 = closes */
    u8 frames; /* 0x02: left */
} YesNoWindow;

/* The whole battle, gBattle */
typedef struct Battle {
    u8 pad0[4];
    s32 enemyIds[5]; /* 0x0004: by column, -1 = none */
    BattleLayer subLayers[4]; /* 0x0018: the four backgrounds of the sub screen */
    u8 pad888[4];
    BattleLayer layers[9]; /* 0x088c: [2] bar of the panels, [3] bar of the reserve, [4] the opening, [7] and [8] move info */
    u8 scriptGraphicsMain[4]; /* 0x1b88: backgrounds that the display list has loaded */
    BattleLayer scriptLayersMain[4]; /* 0x1b8c */
    u8 scriptGraphicsSub[4]; /* 0x23fc */
    BattleLayer scriptLayersSub[4]; /* 0x2400 */
    BattleUnit units[12]; /* 0x2c70 */
    NeighborBonus neighborBonuses[5][2]; /* 0x3690: by column; [0] = from the left neighbour, [1] = from the right one */
    BattleItem items[57]; /* 0x36a4: what the player can use */
    BattleItem itemsAtStart[57]; /* 0x3788 */
    /* Unit index per side and place, -1 = none; places 0 to 2 fight, 3 to 5 are the reserve (only the own side has one). The ROM also
       reads it as one list of twelve */
    union {
        s8 formation[2][6];
        s8 formationList[12];
    }; /* 0x386c */
    BattleTurn turns[200]; /* 0x3878: ring; the turn that is going on is BattleTask.turnHead */
    BattleCmd cmd; /* 0x3eb8: the command that is being carried out */
    BattleResult res; /* 0x3ec6: and what came of it */
    u8 pad43BC[4];
    u8 randIdx; /* 0x43c0 */
    u8 pad43C1;
    u16 randTbl[30]; /* 0x43c2: both consoles of a wireless battle have the same, see BattleRand */
    s16 script[500]; /* 0x43fe: command list for the display, written by BattleScript_Write, run by BattleScript_Run */
    u8 unusedBytes[6][3]; /* 0x47e6: only cleared */
    UnusedPair unusedPairs[6]; /* 0x47f8: only .first is set to -1 */
    s32 screenSwap; /* 0x4828: bit 15 of POWCNT1: 1 = the main screen is the upper one */
    u8 pad482C[2];
    u8 subMode; /* 0x482e: BattleVideo_SetSubMode */
    u8 unusedSubMode; /* 0x482f: read by nothing */
    s32 blendMain[4]; /* 0x4830: first and second planes, their two weights */
    s32 blendSub[4]; /* 0x4840 */
    u8 pad4850[0xE];
    u8 cameraMode; /* 0x485e: CAMERA_... */
    u8 cameraGoesRight; /* 0x485f: CAMERA_SWAYS: the way */
    u16 cameraMaxX; /* 0x4860: width of the background - 256 */
    u16 cameraMaxY; /* 0x4862: height - 192 */
    Split32 cameraSpeedX; /* 0x4864: pixels per frame, 16.16 */
    Split32 cameraSpeedY; /* 0x4868 */
    u16 cameraFrames; /* 0x486c: CAMERA_MOVES: frames left */
    u8 targetFrameFollows; /* 0x486e: 1 = background 0 with the target frames goes with the camera */
    u8 patternState; /* 0x486f: PATTERN_... */
    Split32 patternY; /* 0x4870: background 0 of the sub screen */
    Split32 patternX; /* 0x4874: background 1 of the sub screen */
    BattleSound soundQueue[10]; /* 0x4878 */
    u8 barsLoaded; /* 0x48a0: bits 0 and 1 = the two bar graphics are loaded */
    u8 barsAction; /* 0x48a1: BARS_OPEN, BARS_CLOSE */
    u8 barsKind; /* 0x48a2: BARS_... */
    u8 barsStep; /* 0x48a3: counts up while they open, down while they close */
    FrontPanel frontPanels[3]; /* 0x48a4 */
    u8 frontPanelsShown; /* 0x4e8c */
    u8 messageOpen; /* 0x4e8d */
    u8 pad4E8E[6];
    /* The attribute changes no offset, but the code of Battle_ShowMessage, which needs it. It cannot be seen whether the original had it */
    BattleText texts[56] __attribute__((aligned(4))); /* 0x4e94 */
    u8 ownUnitCount; /* 0x5754 */
    u8 isMultiEnemy; /* 0x5755: 1 = the enemies are the parts of one; the first part holds the HP */
    u8 openingEnemy; /* 0x5756: number of the picture that is scanned */
    u8 enemyPictures; /* 0x5757: how many are to be scanned; 1 when the enemies are the parts of one */
    s8 scanBarHeight; /* 0x5758: in tiles */
    s8 curtainStep; /* 0x5759: the pictures of the sub screen open or close, tile by tile */
    u8 subFade; /* 0x575a: palette effect: of the picture that is scanned, later of the sub screen */
    u8 openingFrames; /* 0x575b */
    s32 scanName; /* 0x575c: SpriteText */
    u8 menuFields[0x6869 - 0x5760]; /* BattleMenus of battle.c */
    u8 targetSide; /* 0x6869: the side on which the player chooses a target, 0 = own, 1 = enemies */
    u8 targetFrameMode; /* 0x686a: 0 = the range of the move is fixed, 1 = the player can shift it, 2 = no target is being chosen */
    u8 penRepeat; /* 0x686b: frames that the pen has been held at the left or right side: every fourth shifts the range */
    s8 menuFrames; /* 0x686c: frames left */
    u8 pad686D[3];
    s32 blinkSprite; /* 0x6870: the sprite that was chosen */
    u8 blinkCount; /* 0x6874 */
    u8 blinkFrames; /* 0x6875 */
    u8 guard[12]; /* 0x6876: masks of the guarded columns, from [0] own side, from [6] enemies */
    u8 guardUnit[12]; /* 0x6882: the unit that guards them until its next command, 0xff = none */
    u8 menuFieldsB[8]; /* 0x688e: BattleMenus of battle.c */
    u8 targetPulse; /* 0x6896: brightness of the target frames */
    u8 menuTouched; /* 0x6897 */
    TargetGauge targetGauges[6]; /* 0x6898 */
    s32 yesNoCursor; /* 0x6c88 */
    YesNoWindow yesNoWindows[2]; /* 0x6c8c */
    u8 yesNoAnswer; /* 0x6c92: 0 = none yet */
    u8 yesNoRow; /* 0x6c93 */
    s8 scriptUnit; /* 0x6c94: unit that acts */
    s8 alwaysMinusOne; /* 0x6c95: set to -1 at the start, never to anything else, but still tested against -1 */
    u8 messageFrames; /* 0x6c96: then the message closes */
    u8 pad6C97;
    u8 enemyIconsShown; /* 0x6c98: bit per icon, kept while the sub screen shows something else */
    u8 pad6C99;
    u8 statsStarted[12]; /* 0x6c9a: by unit; cleared every frame. 1 = BattleStats_ShowHp or ShowMp has already set the start of the gauge */
    u8 pad6CA6[2];
    RisingNumber numbers[12]; /* 0x6ca8 */
    BattleShake shakes[12]; /* 0x6d68 */
    BattleFlash flashes[12]; /* 0x6f18 */
    s8 animatedEnemies[6]; /* 0x6f48: -1 = free */
    EnemyFade fallingEnemies[6]; /* 0x6f4e */
    EnemyFade returningEnemies[6]; /* 0x6f66 */
    u8 pad6F7E[2];
    BgScrollAnim bgAnimMain[4]; /* 0x6f80 */
    BgScrollAnim bgAnimSub[4]; /* 0x6fb0 */
    u8 layerPalettesMain[4]; /* 0x6fe0: palette slots, main screen */
    u8 layerPalettesSub[4]; /* 0x6fe4: the same, sub screen */
    u8 layerFadesMain[4]; /* 0x6fe8: fade slots, main screen */
    u8 layerFadesSub[4]; /* 0x6fec: the same, sub screen */
    s32 scriptCameraX; /* 0x6ff0: per frame, 16.16 */
    s32 scriptCameraY; /* 0x6ff4 */
    u8 scriptCameraFrames; /* 0x6ff8: left */
    u8 pad6FF9[3];
    BgPos bgPosMain[4]; /* 0x6ffc */
    BgPos bgPosSub[4]; /* 0x701c */
    u8 unusedFlag; /* 0x703c: set to 0 when a command is carried out; read by nothing */
    u8 result; /* 0x703d: BATTLE_WON, BATTLE_LOST, BATTLE_FLED; goes to SCRIPT_VAR_BATTLE_OUTCOME */
    s8 firstPick; /* 0x703e: formation change: first unit picked */
    s8 secondPick; /* 0x703f: second unit picked */
    u8 pickColumn; /* 0x7040: column */
    u8 canConfirm; /* 0x7041 */
    s8 unusedTurn; /* 0x7042 */
    u8 pad7043[0x710C - 0x7043];
    s32 leavingCard; /* 0x710c: number of the card that moves away */
    u8 cardsChange; /* 0x7110: CARDS_...; the battle waits until it is CARDS_STAY again */
    u8 cardsStep; /* 0x7111 */
    s8 cardUnits[10]; /* 0x7112: units of the cards before the change */
    s32 expGain[8]; /* 0x711c: by family */
    s16 moneyReward; /* 0x713c */
    u16 itemRewards[5]; /* 0x713e: at most three are used */
    s32 scanId[5]; /* 0x7148: species, 0xffff = none */
    s32 scanRate[6]; /* 0x715c: percent */
    s32 totalExp; /* 0x7174 */
    s32 expToNext[6]; /* 0x7178: by own unit */
    u8 levelUps[6]; /* 0x7190: how many are still to be counted */
    s8 levelUpDue[6]; /* 0x7196: its level-up screen is still to be shown */
    BattleLevelUp levelGains[6]; /* 0x719c: what the level-ups of this battle have added, by own unit */
    u8 levelUpSigns; /* 0x71e4 */
    u8 statusPanelsOpen; /* 0x71e5 */
    s8 levelUpUnit; /* 0x71e6: whose level-up screen is open */
    u8 levelUpWindow; /* 0x71e7 */
    s32 figures[3]; /* 0x71e8: characters of the own front on the result screen */
    s8 figureFrames[3]; /* 0x71f4 */
    u8 pad71F7;
    DigimonData before; /* 0x71f8: a Digimon before its level-up, the record of Digimon_Find */
    DigimonData after; /* 0x735c: and after it */
    u8 linkChild; /* 0x74c0: 0 = host, 1 = child of the wireless connection */
    u8 playAgain[5]; /* 0x74c1: [0] = 1: both players want another battle */
    u8 ownRematchAnswer; /* 0x74c6: 1 = once again, 2 = no */
    u8 partnerRematchAnswer; /* 0x74c7: the same, 0 = not here yet */
    u8 linkBattleLost; /* 0x74c8 */
    u8 pad74C9; /* 0x74c9 */
    u16 wirelessWins; /* 0x74ca */
    u16 wirelessLosses; /* 0x74cc */
    u8 pad74CE[2];
    u8 bossPhase; /* 0x74d0: how many times the boss has changed itself, Battle_GetBossChange */
    u8 pad74D1[3];
} Battle; /* 0x74d4 */

/* Record that Enemy_GetRecord returns. The fields in front of the moves: BattleUnit_Fill copies them into a UnitCore */
typedef struct EnemyData {
    u16 species; /* 0x00 */
    s8 level; /* 0x02 */
    u8 family;
    s32 hp; /* 0x04 */
    s16 mp; /* 0x08 */
    s16 attack; /* 0x0a */
    s16 defense; /* 0x0c */
    s16 spirit; /* 0x0e */
    s16 speed; /* 0x10 */
    s16 evade; /* 0x12 */
    s16 resist[8]; /* 0x14 */
    u8 elements; /* 0x24 */
    u8 pad25;
    s16 traits[4]; /* 0x26 */
    u16 moves[7]; /* 0x2e: 0xffff = none */
    s32 exp[8]; /* 0x3c */
    s16 canFlee; /* 0x5c */
    s16 fleeChance; /* 0x5e */
} EnemyData;

/* Record that Move_GetRecord returns. The ROM reads the word at 0x10 as single bits (MoveData), as wider fields and as plain halves
   (MoveTargeting): two types, because one union would change the names in every function */
typedef struct MoveEffect {
    u8 type;
    u8 isPercent;
    s16 value;
} MoveEffect;

typedef struct MoveData {
    u16 id; /* 0x00 */
    s16 mpCost; /* 0x02 */
    u8 element; /* 0x04 */
    u8 kind; /* 0x05 */
    MoveEffect effects[2]; /* 0x06 */
    u8 padE[2];
    u32 scopeAndCount : 24; /* 0x10 */
    u32 range0 : 1;
    u32 range1 : 1;
    u32 range2 : 1;
    u32 range3 : 1;
    u32 range4 : 1;
    u32 useFlags : 3;
    u8 duration; /* 0x14 */
    u8 accuracy; /* 0x15 */
    u8 crit; /* 0x16 */
    u8 stunChance; /* 0x17 */
    u8 levelAndUnused[4];
} MoveData; /* 0x1c */

typedef struct MoveTargeting {
    u16 id;
    s16 mpCost;
    u8 element;
    u8 kind;
    MoveEffect effects[2]; /* 0x06 */
    u8 padE[2];
    union {
        struct {
            u32 scope : 16;
            u32 count : 8;
            u32 range : 5;
            u32 unusedBit : 1;
            u32 ownSide : 1; /* 1 = the targets stand on the side of the user */
            u32 fixed : 1;
        } b;
        struct {
            u16 scope;
            u8 count;
            u8 range;
        } w;
    } t; /* 0x10 */
    u8 duration;
    u8 accuracy;
    u8 crit;
    u8 stunChance;
    u8 levelAndUnused[4];
} MoveTargeting;

/* ---- variables ---- */

extern Battle *gBattle;

/* ---- functions, by the file that defines them ---- */

/* battle/battle_action.c */
u8 Battle_TickBuff(Battle *battle, s32 unitIndex);
u8 Battle_TickAilment(Battle *battle, s32 unitIndex);
s32 Battle_StatusActionOverride(Battle *battle, s32 unitIndex);
s32 Battle_CheckWild(Battle *battle, s32 unitIndex);
s32 Battle_CheckDisobey(Battle *battle, s32 unitIndex);
s32 Battle_GetBossChange(Battle *battle, s32 species, s32 isPeek); /* BOSS_CHANGE_... */
void Battle_ResolveAction(Battle *battle, s8 unitIndex);
s32 Battle_AddHp(Battle *battle, s8 unitIndex, s32 amount);
s32 Battle_AddMp(Battle *battle, s8 unitIndex, s32 amount);
s32 Battle_ComputeExpReward(Battle *battle);
void Battle_ComputeDrops(Battle *battle);
void Battle_ComputeScanRates(Battle *battle);

/* battle/enemy_ai.c */
void AI_ChooseAction(Battle *battle, s8 unitIndex);

#endif
