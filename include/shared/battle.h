/* What the rest of the game knows of the battle: its setup, its result, bonuses, panels, enemies. */
#ifndef SHARED_BATTLE_H
#define SHARED_BATTLE_H
#include "types.h"
#include "shared/common.h"

struct DigimonData;

/* ---- constants ---- */

/* First parameter of the functions StatBonus_, EquipBonus_ and Trait_LoadOf: whose Digimon the id means */
enum {
    OWNER_PLAYER = 0,
    OWNER_ENEMY = 1,                /* the id is a species */
    OWNER_OPPONENT = 2              /* the other player of a wireless battle */
};

/* BattleSetup_SetFlags */
enum {
    BATTLE_FLAG_NO_ESCAPE = 1,      /* fleeing always fails, as it does with BATTLE_FLAG_NOT_RANDOM */
    BATTLE_FLAG_NO_REWARDS = 2,     /* no items and no money at the end */
    BATTLE_FLAG_NOT_RANDOM = 4,     /* set by the battle itself when the enemies were not drawn */
    BATTLE_FLAG_ACTIVE_ONLY = 8,    /* only the three Digimon in front take part */
    BATTLE_FLAG_NO_ITEMS = 0x10,
    BATTLE_FLAG_LOSS_ALLOWED = 0x20,        /* a lost battle does not set the event flags of a defeat, the script goes on */
    BATTLE_FLAG_LINK = 0x40,        /* wireless battle against another player */
    BATTLE_FLAG_NO_FADE_IN = 0x80   /* the screens stay dark after the battle */
};

/* Battle_GetResult */
enum {
    BATTLE_RUNNING = 0,
    BATTLE_ENDED = 1,
    BATTLE_BROKEN_OFF = 2           /* the wireless connection was lost */
};

/* Battle.result, which way the battle ended; goes to SCRIPT_VAR_BATTLE_OUTCOME */
enum {
    BATTLE_WON = 0,
    BATTLE_LOST = 1,
    BATTLE_FLED = 2
};

/* Item_GetEffectFlags: what an item does, as bits */
enum {
    ITEM_EFFECT_HP = 1,
    ITEM_EFFECT_MP = 2,
    ITEM_EFFECT_CURE = 4,
    ITEM_EFFECT_REVIVE = 8
};

/* Effects of the traits (Trait_GetEffect, Trait_SumEffect), after the texts of the traits. 5 to 12: resistance to an element, see
 * StatBonus_GetElementResist. */
enum {
    TRAIT_ATTACK = 1,
    TRAIT_DEFENSE = 2,
    TRAIT_SPIRIT = 3,
    TRAIT_SPEED = 4,
    TRAIT_RESIST_ALL_ELEMENTS = 0xc,
    TRAIT_RESIST_AILMENT = 0xd,     /* 0xd to 0x11: plus the number of the ailment */
    TRAIT_RESIST_ALL_AILMENTS = 0x12,
    TRAIT_ACCURACY = 0x13,
    TRAIT_EVADE = 0x14,
    TRAIT_CRITICAL = 0x15,
    TRAIT_FLEE = 0x16,
    TRAIT_DAMAGE = 0x17,
    TRAIT_MONEY = 0x18,
    TRAIT_EXP = 0x19,
    TRAIT_MP_COST = 0x1b,
    TRAIT_AILMENT_TURNS = 0x1c,     /* "Increases the time the attack is in effect" */
    TRAIT_NO_POISON = 0x1d,
    TRAIT_NO_PARALYSIS = 0x1e,
    TRAIT_NO_CONFUSION = 0x1f,
    TRAIT_NO_SLEEP = 0x20,
    TRAIT_NO_STUN = 0x21,
    TRAIT_LESS_DARK_DAMAGE = 0x24,  /* this and the next two: no trait has them, the names follow Battle_ElementTraitReduction */
    TRAIT_LESS_HOLY_DAMAGE = 0x25,
    TRAIT_LESS_STEEL_DAMAGE = 0x26,
    TRAIT_LESS_FIRE_DAMAGE = 0x27,
    TRAIT_LESS_THUNDER_DAMAGE = 0x28,
    TRAIT_LESS_WATER_DAMAGE = 0x29,
    TRAIT_LESS_WIND_DAMAGE = 0x2a,
    TRAIT_LESS_DAMAGE = 0x2b,       /* "Reduce non-attribute damage", but the code uses it for every element except earth */
    TRAIT_HEALING = 0x2c,
    TRAIT_SCAN_RATE = 0x2e,
    TRAIT_NO_AILMENTS = 0x31        /* "Voids all status disorders" */
};

/* ---- types ---- */

/* A condition on an event flag */
typedef struct EncounterFlagTest {
    u16 eventFlag : 15;             /* 0xc80 = no condition */
    u16 wanted : 1;                 /* the value that the flag must have */
} EncounterFlagTest;

/* An enemy that can appear at a place: when both tests of group A hold, or both of group B */
typedef struct EncounterEnemy {
    s16 species;
    EncounterFlagTest groupA1;
    EncounterFlagTest groupA2;
    EncounterFlagTest groupB1;
    EncounterFlagTest groupB2;
    u8 unreadA[8];
    s16 rate;                       /* weight in the draw */
    s16 dropTable;
    s16 rareDrop;                   /* item */
} EncounterEnemy;

/* The file /dat/ec/e*.bin: the random enemies of a place, for Encounter_ChooseEnemies */
typedef struct EncounterTable {
    s16 count;
    s16 minGain;                    /* 0x02: gain of a step, drawn anew every 100 steps */
    s16 maxGain;                    /* 0x04 */
    u8 unread6[0xa];
    EncounterEnemy entries[16];     /* the files have 14 at most */
    u8 moreEntries[0x1C4];          /* rest of the buffer for the file */
} EncounterTable; /* 0x354 */

/* HP and MP of one unit as the gauges show them, while they move (battle_panels.c, BattlePanel_GetStat) */
typedef struct BattleStat {
    s16 lastHp;         /* 0x00: before the last change */
    s16 hp;             /* 0x02: where shownHp goes */
    s16 shownHp;        /* 0x04 */
    s16 maxHp;          /* 0x06 */
    s16 mp;             /* 0x08: where shownMp goes */
    s16 shownMp;        /* 0x0A */
    s16 maxMp;          /* 0x0C */
    u8 hpFrames;        /* 0x0E: frames left until shownHp has reached hp */
    u8 mpFrames;        /* 0x0F */
    u8 ailment;         /* 0x10: AILMENT_... */
    u8 shownAilment;    /* 0x11 */
    u8 level;           /* 0x12 */
    u8 pad13;
    s32 id;             /* 0x14: of the Digimon; the species for an enemy */
    Split32 hpMoving;   /* 0x18: shownHp with 16 more bits */
    Split32 hpStep;     /* 0x1C */
    Split32 mpMoving;   /* 0x20 */
    Split32 mpStep;     /* 0x24 */
} BattleStat; /* 0x28 */

/* Text position and its settings, copied into the text of a task when it is made */
typedef struct TextTemplate {
    s16 x;              /* 0x00 */
    s16 y;              /* 0x02 */
    u32 flags;          /* 0x04 */
    u16 bg;             /* 0x08 */
    u8 unusedA[4];
    u16 tile;           /* 0x0E */
    u16 font;           /* 0x10 */
    u8 unused12[4];
    s16 width;          /* 0x16 */
    s16 height;         /* 0x18 */
    u8 unused1A[6];
    u32 buffer;         /* 0x20 */
    u32 map;            /* 0x24 */
    s32 unused28;       /* 0x28: read by nothing */
} TextTemplate;

/* The two files of one animation of tiles in a battle background: when which tiles are shown, and the tiles */
typedef struct BattleBgAnimFiles {
    char *animFile;
    char *charsFile;
} BattleBgAnimFiles;

/* ---- variables ---- */

extern EncounterTable gEncounterTable;
extern u8 gLockedBattleCommands;        /* bits of the commands that are locked in this battle */
extern s32 gBattleEnemiesForDrops[5];   /* species of the enemies whose drops are still to come, -1 = none */

/* ---- functions, by the file that defines them ---- */

/* battle/battle_scene.c */
void BattleScene_Task(void);
void LinkBattleScene_Task(void);
void Battle_SetResult(u8 result); /* BATTLE_RUNNING, ... */
u8 Battle_GetResult(void);
/* The Digimon of the other player; they return a DigimonData or 0 */
void LinkOpponent_Clear(void);
void *LinkOpponent_GetFormation(void);
void LinkOpponent_SetFormation(const void *ids);
void *LinkOpponent_GetDigimon(s8 index);
void *LinkOpponent_FindDigimon(s32 id);
void LinkOpponent_SetDigimon(s8 index, const void *digimon);
/* What they wear: number of the item, 0xffff = nothing */
u16 LinkOpponent_GetEquip1(s32 digimonId);
s32 LinkOpponent_AddEquip1(s32 digimonId, u16 kind);
u16 LinkOpponent_GetEquip2(s32 digimonId);
s32 LinkOpponent_AddEquip2(s32 digimonId, u16 kind);
u16 LinkOpponent_GetEquip3(s32 digimonId);
s32 LinkOpponent_AddEquip3(s32 digimonId, u16 kind);
u8 LinkBattle_GetHandicap(s32 side);
void LinkBattle_SetHandicap(s32 side, u8 handicap);
void Bag_AddOrOffer(u16 item);

/* battle/battle_values.c */
void BattleSetup_Init(void);
void Enemy_GetFixedReward(s32 species, u16 *item, s32 *money);
void Encounter_ChooseEnemies(u16 unusedA, s32 unusedB);
void BattleSetup_SetRandomEncounter(u8 isRandom);
u8 BattleSetup_IsRandomEncounter(void);
void BattleSetup_SetFlags(u8 flags); /* BATTLE_FLAG_... */
void BattleSetup_AddFlags(u8 flags);
u8 BattleSetup_GetFlags(void);
void BattleSetup_SetBackground(u8 background);
u8 BattleSetup_GetBackground(void);
void BattleSetup_SetMusic(s16 music);
s16 BattleSetup_GetMusic(void);
void BattleSetup_SetEnemies(s32 species0, s32 species1, s32 species2, s32 species3, s32 species4);
void *BattleSetup_GetEnemies(void);
void BattleSetup_SetLockedCommands(u8 commands);
u8 BattleSetup_GetLockedCommands(void);
s32 Battle_IsFriendshipDue(void);
u8 Move_GetKind(u16 move);
s16 Move_Heal(u16 move, struct DigimonData *user, struct DigimonData *target);
s32 Item_UseOnDigimon(u16 item, void *target);
s32 Item_GetEffectFlags(u16 item); /* ITEM_EFFECT_... */
s16 Item_GetAmount(u16 item, s32 max);
u8 Trait_GetEffect(u8 trait); /* TRAIT_... */
s32 Trait_GetValue(u8 trait, s32 base);
s32 Trait_SumEffect(u8 effect, s32 base, s16 *traits);
void EquipCache_Clear(void);
/* What traits and equipment add to a value. owner: OWNER_... */
s32 StatBonus_GetAttack(s32 owner, s32 id);
s32 StatBonus_GetAttackOf(s32 owner, s32 id, struct DigimonData *digimon);
s32 StatBonus_GetDefense(s32 owner, s32 id);
s32 StatBonus_GetDefenseOf(s32 owner, s32 id, struct DigimonData *digimon);
s32 StatBonus_GetSpirit(s32 owner, s32 id);
s32 StatBonus_GetSpiritOf(s32 owner, s32 id, struct DigimonData *digimon);
s32 StatBonus_GetSpeed(s32 owner, s32 id);
s32 StatBonus_GetSpeedOf(s32 owner, s32 id, struct DigimonData *digimon);
s32 StatBonus_GetAccuracy(s32 owner, s32 id);
s32 StatBonus_GetEvade(s32 owner, s32 id);
s32 StatBonus_GetCritical(s32 owner, s32 id);
s32 StatBonus_GetFlee(s32 owner, s32 id);
s32 StatBonus_GetDamage(s32 owner, s32 id);
s32 StatBonus_GetMoney(s32 owner, s32 id);
s32 StatBonus_GetExp(s32 owner, s32 id);
s32 StatBonus_GetElementResist(s32 owner, s32 id, u8 element); /* ELEMENT_... */
s32 StatBonus_GetAilmentResist(s32 owner, s32 id, u8 ailment); /* AILMENT_... */
/* expByFamily: eight words, by FAMILY_... */
s32 Digimon_AddExpById(s32 id, s32 *expByFamily);
u32 Digimon_GetExpToNextById(s32 id);
s32 Digimon_GetLevelExp(struct DigimonData *digimon, s16 level);
s32 Digimon_GetLevelExpById(s32 id, s16 level);
s32 Digimon_CountLevelUpsById(s32 id, u32 exp);
void Digimon_AddLevelUpGains(s32 id, s16 *sums);
s32 Digimon_GainExp(struct DigimonData *digimon, s32 *expByFamily);
void LevelUp_AddTamerPoints(s16 oldLevel, s32 newLevel); /* does nothing */
s32 MultiEnemy_CountParts(s32 species);
s32 MultiEnemy_GetFirstPart(s32 species);
u16 TouchArea_Check(void *list, s32 count);
s32 Encounter_GetDropTableAt(u8 position);
s32 Encounter_GetRareDropAt(u8 position);

/* battle/battle_panels.c */
void BattlePanel_UpdateAll(void);
void BattlePanel_InitAll(void);
void BattlePanel_FreeTexts(void);
void *BattlePanel_GetStat(s8 unit); /* record of 0x28 bytes */
void *BattlePanel_Get(u8 slot); /* record of 0x220 bytes */
s32 BattlePanel_TakeChanged(s32 unit);
void BattlePanel_MarkChanged(s32 unit);
void BattlePanel_InitGauges(void *panel, s32 width);
void BattlePanel_FreeGauges(void *panel);
void BattlePanel_SetStartPos(void *panel, s32 x, s32 y);
void BattlePanel_Reserve(s8 unit);
void BattlePanel_Create(s8 unit, s16 x, s16 y);
void BattlePanel_Delete(s8 unit);
void BattlePanel_SetPos(s8 unit, s16 x, s16 y);
void BattlePanel_Move(s32 deleteAtEnd, s8 unit, Split32 x, Split32 y, u16 frames, u16 wait);
s32 BattlePanel_IsStill(s8 unit);
void BattlePanel_SetPriority(s8 unit, u16 priority);
void BattlePanel_SetStat(s8 unit, s32 digimonId, s16 oldHp, s16 oldMp);
u8 BattlePanel_GetFrameSprite(s8 unit);
s32 BattlePanel_FindSlot(s32 unit);
void BattlePanel_RedrawIcon(s8 unit);

/* battle/battle.c */
void BattleLink_OnReceive(s32 version, s32 message);
void Battle_Start(u8 isTest);
void *Battle_Get(void);
s32 BattleRand(s32 count);
void BattleLayer_Load(s32 graphic, void *layer); /* layer: a BattleLayer or its first 0x18 bytes */
void BattleLayer_Release(void *layer);
/* They only call the functions of sprites.h and of battle_panels.c with almost the same name */
void BattleSprites_UpdateAll(void);
void BattleSprites_InitAll(void);
void Battle_UpdatePanels(void);
void Battle_InitPanels(void);
void Battle_FreePanelTexts(void);
void Battle_ReservePanel(s8 unit);
void Battle_CreatePanel(s8 unit, s16 x, s16 y);
void Battle_DeletePanel(s8 unit);
void Battle_SetPanelPos(s8 unit, s16 x, s16 y);
void Battle_SetPanelPriority(s8 unit, u16 priority);
void Battle_SetPanelStat(s8 unit, s32 digimonId, s16 oldHp, s16 oldMp);

/* battle/link_battle_setup.c */
void LinkBattleSetup_Connect(void);
u8 LinkBattleSetup_GetConnectResult(void);
void LinkBattleSetup_Start(void);
u8 LinkBattleSetup_GetResult(void);
u8 Battle_IsMovieRoundDone(void); /* 1 also when no movie runs */

/* battle/battle_background.c */
void BattleBg_ResetScroll(void);
void BattleBg_Start(void);
void BattleBg_Show(s32 map, s16 x, s16 y);
void BattleBg_DisableTouch(void);
void BattleBg_EnableTouch(void);
void BattleBg_SetScroll(s16 x, s16 y);
void BattleBg_AddScroll(Split32 x, Split32 y);

#endif
