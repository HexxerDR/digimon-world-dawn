/* Overlay 2, file 022483E0: how one battle action is resolved, what a unit does in place of its command, experience, drops, scan rates and
 * fleeing. 21 functions 0x022483E0-0x0224C298. Own data: .bss 0x0225ED04. */
#include "types.h"
#include "shared/battle.h"
#include "shared/battle_work.h"
#include "shared/farm.h"
#include "shared/menu.h"
#include "shared/save.h"
#include "shared/save_data.h"

/* words of gBattleHitState */
enum {
    HIT_STATE_ATTACKER_HP = 0,      /* HP the attacker still has after the counterattacks of the units hit so far */
    HIT_STATE_COUNTER = 1,          /* HP the last counterattack has cost it */
    HIT_STATE_IS_ATTACK = 2,        /* 1 = the move is a MOVE_ATTACK */
    HIT_STATE_HITS = 3,             /* calls of Battle_ApplyHit for this target mask */
    HIT_STATE_IS_WIDE = 4           /* the move reaches more than one column; nothing reads it */
};

enum {
    BATTLE_ITEMS = 57,              /* length of Battle.items */
    FIRST_BOSS = 502,               /* enemies from this species on leave a fixed reward (Enemy_GetFixedReward) */
    DROP_TABLE_ROWS = 8,
    NO_DROP_TABLE = 0xFFFF,         /* Encounter_GetDropTableAt */
    ITEM_REWARDS = 3,               /* Battle.itemRewards */
    ACTION_TARGETS = 5,             /* BattleCmd.targets */
    HITS_PER_TARGET = 12,           /* BattleResult.hits */
    HIT_UNITS = 6,                  /* BattleResult.counterUnits; places of a formation */
    UNIT_MOVES = 7,                 /* UnitCore.moves */
    TURN_RING = 200,                /* Battle.turns */
    EXP_FAMILIES = 8,
    ESCAPE_ROLL = 106,              /* Battle_TryEscape: a random number below this */
    ENEMIES_FOR_DROPS = 5,          /* gBattleEnemiesForDrops */
    MULTI_ENEMY_PARTS = 5,
    NOBODY_GUARDS = 0xFF,           /* Battle.guardUnit */
    DIGIMON_NO_AILMENT = 0xFFFF,    /* DigimonData.ailment; a unit has AILMENT_NONE, 0xff */
    CORE_FELL_ONCE = 1              /* UnitCore.flags: the friendship has gone down already */
};

/* Percent roll of the ailments. As an inline function, because the ROM makes a 0 or 1 of the comparison before it tests it. */
static inline BOOL Battle_Chance(s32 chance) {
    return chance > BattleRand(101);
}

BOOL Battle_TryEscape(Battle *battle, s32 unitIndex);
BOOL Battle_UnitHasTrait(Battle *battle, s32 unitIndex, s32 effect);
s16 Battle_MpCostAfterTraits(Battle *battle, s32 unitIndex, s16 cost);
u8 Battle_AilmentTurnsAfterTraits(Battle *battle, s32 unitIndex, u8 turns);
s32 Battle_ElementTraitReduction(Battle *battle, s32 unitIndex, s32 element, s32 damage);
void BattleUnit_ToDigimon(UnitCore *core, DigimonData *digimon);
void BattleUnit_FromDigimon(UnitCore *core, DigimonData *digimon);
void Battle_UseUpItem(Battle *battle, u16 item);
void Battle_ApplyHit(UnitCore *core, BattleHit *hit);

/* .bss 0x0225ED04: HIT_STATE_... */
s32 gBattleHitState[5];

/* Inline functions, because the ROM makes a 0 or 1 of each of these conditions before it tests it; the compiler does that only for
   inlined functions. */
static inline BOOL Battle_Roll(s32 chance, s32 outOf) {
    return chance > BattleRand(outOf);
}

static inline BOOL Battle_FlagSet(s32 mask) {
    return (BattleSetup_GetFlags() & mask) != 0;
}

static inline BOOL Battle_FlagClear(s32 mask) {
    return (BattleSetup_GetFlags() & mask) == 0;
}

static inline BOOL Battle_RollEff(MoveData *moveData, s32 effect, s32 outOf) {
    return moveData->effects[effect].value > BattleRand(outOf);
}

static inline BOOL Battle_ElemMatch(u8 elements, u8 bit) {
    return elements & bit;
}

/* Row of the drop table that Encounter_GetDrops returns */
typedef struct DropEntry {
    s16 weight;     /* out of 200 */
    s16 reward;     /* 0 or more = item, below 0 = money */
} DropEntry;

/* Trait record that Trait_GetRecord returns: TraitRow of digimon_tables.h */
typedef struct TraitRecord {
    u16 id;
    u16 stack;      /* 0x02: 0 = only the largest value counts, else they are added */
    u8 effect;      /* 0x04: TRAIT_... */
    u8 mode;        /* 0x05 */
    s16 value;      /* 0x06 */
} TraitRecord;

/* 0x022483E0 counts down the buff of a unit; at the end it goes away with its part of the stats. Returns the buff that ended or
   BUFF_NONE. Oddities of the original: buff / 2 is the right row only for the buffs of attack to speed (BUFF_RESIST_DARK_UP clears
   the accuracy, for example), BUFF_RESIST_ALL_... leaves the first resistance alone, and for an enemy made of several parts (only its
   first part is counted) the loop runs six times over the same unit. */
u8 Battle_TickBuff(Battle *battle, s32 unitIndex) {
    u8 buff;
    UnitCore *core;
    BattleUnit *unit;
    s32 i;
    s32 count;
    s32 row;

    unit = &battle->units[unitIndex];
    core = &unit->core;
    buff = core->buff;
    if (buff != BUFF_NONE) {
        if (core->buffTurns == 0) {
            if (MultiEnemy_CountParts(core->species) >= 2) {
                if (core->species == MultiEnemy_GetFirstPart(core->species)) {
                    unit = &battle->units[BATTLE_FIRST_ENEMY];
                    count = 6;
                } else {
                    return BUFF_NONE;
                }
            } else {
                count = 1;
            }
            for (i = 0; i < count; i++) {
                core = &unit->core;
                core->buff = BUFF_NONE;
                if (buff == BUFF_RESIST_ALL_UP || buff == BUFF_RESIST_ALL_DOWN) {
                    for (row = STAT_RESIST + ELEMENT_DARK; row < STAT_ROWS; row++) {
                        core->stats[row][STAT_BUFF] = 0;
                    }
                } else if (buff != BUFF_COUNTER) {
                    core->stats[buff / 2][STAT_BUFF] = 0;
                }
            }
            return buff;
        }
        core->buffTurns--;
    }
    return BUFF_NONE;
}

/* 0x022484DC counts down the ailment of a unit; returns the one that ended or AILMENT_NONE */
u8 Battle_TickAilment(Battle *battle, s32 unitIndex) {
    BattleUnit *unit = &battle->units[unitIndex];
    u8 ailment = unit->core.ailment;
    if (ailment != AILMENT_NONE) {
        if (unit->core.ailmentTurns == 0) {
            unit->core.ailment = AILMENT_NONE;
            unit->core.poisonDamage = 0;
            return ailment;
        }
        unit->core.ailmentTurns--;
    }
    return AILMENT_NONE;
}

/* 0x02248528 what a unit does because of its ailment, a COMMAND_..., or 0 = it acts as it should. Confusion: it acts if friendship - 25
   is above a random number of 0 to 100; paralysis: if 20 is; sleep: never. */
s32 Battle_StatusActionOverride(Battle *battle, s32 unitIndex) {
    BattleUnit *unit = &battle->units[unitIndex];
    s32 command;
    s32 chance = unit->core.friendship;

    switch (unit->core.ailment) {
    case AILMENT_CONFUSION:
        chance -= 25;
        command = COMMAND_CONFUSED;
        break;
    case AILMENT_PARALYSIS:
        chance = 20;
        command = COMMAND_PARALYZED;
        break;
    case AILMENT_SLEEP:
        chance = 0;
        command = COMMAND_ASLEEP;
        break;
    case AILMENT_POISON:
    case AILMENT_DEATH:
    default:
        command = 0;
        break;
    }
    if (command != 0 && (chance <= 0 || !Battle_Chance(chance))) {
        return command;
    }
    return 0;
}

/* 0x022485D4 shall the unit act wild? Always 0: it reads the stage and does nothing with it. The caller at
   0x02231F9C asks only for COMMAND_WILD. */
s32 Battle_CheckWild(Battle *battle, s32 unitIndex) {
    Species_GetStage(battle->units[unitIndex].core.species);
    return 0;
}

/* 0x022485F4 an own unit with a friendship below 33 does not obey in one of four turns: COMMAND_DISOBEYS, else 0 */
s32 Battle_CheckDisobey(Battle *battle, s32 unitIndex) {
    s32 friendship = battle->units[unitIndex].core.friendship;

    if (unitIndex <= BATTLE_LAST_OWN && friendship < 33 && BattleRand(4) == 0) {
        return COMMAND_DISOBEYS;
    }
    return 0;
}

#define HP_BELOW(percent) (unit->core.hp < unit->core.maxHp * (percent) / 100)

/* 0x02248638 is it time for an enemy made of several parts to change itself? Answer: BOSS_CHANGE_... bits, 0 = no. Each boss has one to
   three steps, each with its limit of HP; the numbers are the species of the first parts (gMultiEnemyParts). isPeek 1 = only ask,
   0 = go on to the next step. */
s32 Battle_GetBossChange(Battle *battle, s32 species, s32 isPeek)
{
    BattleUnit *unit = &battle->units[battle->cmd.unit];
    s32 changes = 0;

    if (battle->cmd.unit > BATTLE_LAST_OWN && MultiEnemy_CountParts(MultiEnemy_GetFirstPart(species)) >= 2) {
        switch (MultiEnemy_GetFirstPart(species)) {
        case 502:
        case 555:
        case 558:
            if (battle->bossPhase == 0 && HP_BELOW(50)) {
                changes = BOSS_CHANGE_RESISTANCES;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            }
            break;
        case 505:
        case 508:
            if (battle->bossPhase == 0 && HP_BELOW(60)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_ATTACK | BOSS_CHANGE_DEFENSE;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            }
            break;
        case 511:
            if (battle->bossPhase == 0 && HP_BELOW(80)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_DEFENSE;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 1 && HP_BELOW(40)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_ATTACK | BOSS_CHANGE_DEFENSE;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            }
            break;
        case 514:
            if (battle->bossPhase == 0 && HP_BELOW(80)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_SPIRIT;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 1 && HP_BELOW(60)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_DEFENSE | BOSS_CHANGE_SPIRIT;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 2 && HP_BELOW(40)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_ATTACK | BOSS_CHANGE_SPIRIT;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            }
            break;
        case 518:
        case 521:
            if (battle->bossPhase == 0 && HP_BELOW(70)) {
                changes = BOSS_CHANGE_RESISTANCES;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 1 && HP_BELOW(40)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_DEFENSE;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            }
            break;
        case 524:
        case 527:
            if (battle->bossPhase == 0 && HP_BELOW(70)) {
                changes = BOSS_CHANGE_RESISTANCES;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 1 && HP_BELOW(40)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_ATTACK;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            }
            break;
        case 530:
        case 691:
            if (battle->bossPhase == 0 && HP_BELOW(80)) {
                changes = BOSS_CHANGE_RESISTANCES;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 1 && HP_BELOW(50)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_ATTACK | BOSS_CHANGE_SPIRIT;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 2 && HP_BELOW(30)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_DEFENSE;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            }
            break;
        case 533:
        case 697:
            if (battle->bossPhase == 0 && HP_BELOW(90)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_SPIRIT;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 1 && HP_BELOW(70)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_SPIRIT;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 2 && HP_BELOW(50)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_ATTACK | BOSS_CHANGE_DEFENSE;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            }
            break;
        case 536:
        case 538:
            if (battle->bossPhase == 0 && HP_BELOW(80)) {
                changes = BOSS_CHANGE_RESISTANCES;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 1 && HP_BELOW(60)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_ATTACK;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            } else if (battle->bossPhase == 2 && HP_BELOW(40)) {
                changes = BOSS_CHANGE_RESISTANCES | BOSS_CHANGE_DEFENSE;
                if (isPeek == 0) {
                    battle->bossPhase++;
                }
            }
            break;
        }
    }
    return changes;
}

/* 0x02248DDC carries out Battle.cmd and writes to Battle.res what came of it; the units have their new values already, the display
   follows later from res. "sum" of a stat = base + buff + formation; the level and the elements are those of the attacker.

   Attack (float):
     base     = attack sum + 0.75 * spirit sum, in a wireless battle * 1.2
     strength = base * (1 + level / 400) / 4 * (2 + power / 14)
     chance to hit, out of 1000 = accuracy * (1000 - evade) / 1000, 20 more if the move has an element of the attacker, with
       accuracy = (accuracy base + buff + accuracy of the move) * 10 + level * 2
       evade    = (evade base + buff of the target) * 10 + level * 2 (the attacker's level here too)
     damage   = strength - (defense sum + spirit sum / 2) * (power / 64 + 0.4)
       * 115 % for an element of the attacker; less (resistance - 500) / 10 percent; less the traits against the element
       critical (chance in percent: that of the unit + that of the move, 5 more for the own element, once again for each target):
         half more; otherwise half for a guarded column. Then 95 to 105 % at random, plus the flat bonus; 1 to 9999.
     If the target survives, in this order: it wakes up; BUFF_COUNTER sends buffValue percent back in half of the cases; a buff of the
     move always takes hold; or an ailment with (value - resistance) out of 1000 (paralysis, confusion and sleep not
     over another ailment); and without an ailment a stun with (stunChance - resistance) percent.
   Status move: buff with a chance in percent of (spirit sum + 5 * level) * 101 / (the same of the target); ailment with
     (spirit sum + 5 * level) * 100 / (the same of the target + resistance) and also value out of 1000. On the own side the percent chance
     is always met.
   Oddity of the original: MOVE_EFFECT_RESIST_OWN, which no move has, counts the elements in the order of ELEMENT_..., but BUFF_... has
   another order. */
void Battle_ResolveAction(Battle *battle, s8 unitIndex) {
    DigimonData userCopy;
    DigimonData targetCopy;
    u8 isEnemy;
    BOOL isHit;
    u8 hitIndex;
    u8 criticalChance;
    BOOL isImmune;
    s32 targetHp;
    s32 userSpirit;
    s32 targetSpirit;
    s32 accuracy;
    s32 flatDamage;
    BattleCmd *cmd;
    BattleResult *res;
    BattleUnit *target;
    BattleHit *itemHits;
    u8 enemyGuard;
    u8 ownGuard;
    BattleUnit *unit;
    u8 resultIndex;
    long t;
    s32 jj;
    BattleHit *hitRow;
    BattleHit *hit;
    u8 ailment;             /* also a counter while a new target is looked for */
    s32 ii;
    s32 i;
    float strength;
    s32 count;
    s32 chance;             /* also the evade of the target */
    u8 elementBit;
    s32 targetIndex;
    s32 bonus;
    u8 buff;
    s32 stat;
    UnitCore *targetCore;
    MoveData *moveData;
    s32 damage;             /* later the chance of an effect, or the resistance of the target */
    u8 turns;
    s32 k;
    s32 j;
    UnitCore *core;
    u16 move;

    gBattleHitState[HIT_STATE_IS_WIDE] = 0;
    gBattleHitState[HIT_STATE_IS_ATTACK] = 0;
    gBattleHitState[HIT_STATE_HITS] = 0;
    cmd = &battle->cmd;
    res = &battle->res;
    for (t = 0, hitRow = res->hits[0]; t < ACTION_TARGETS; hitRow += HITS_PER_TARGET, t++) {
        res->targets[t] = 0;
        res->hpDrain[t] = 0;
        res->mpDrain[t] = 0;
        res->counterDamage[t] = 0;
        for (jj = 0, hit = hitRow; jj < HITS_PER_TARGET; jj++, hit++) {
            hit->slot = -1;
            hit->result = HIT_NONE;
            hit->hpDelta = 0;
            hit->mpDelta = 0;
            hit->mpHealed = 0;
            hit->mpLost = 0;
            hit->ailment = AILMENT_NONE;
            hit->cured = AILMENT_NONE;
            hit->buff = BUFF_NONE;
            hit->poisonDamage = 0;
        }
    }
    ailment = AILMENT_NONE;
    res->unit = cmd->unit;
    res->move = cmd->move;
    for (k = 0; k < BATTLE_UNITS; k++) {
        if (cmd->unit == battle->guardUnit[k]) {
            battle->guard[k] = 0;
            battle->guardUnit[k] = NOBODY_GUARDS;
        }
    }
    enemyGuard = 0;
    for (i = BATTLE_FIRST_ENEMY; i < BATTLE_FIRST_ENEMY + BATTLE_COLUMNS; i++) {
        enemyGuard |= battle->guard[i];
    }
    ownGuard = 0;
    for (i = 0; i < BATTLE_COLUMNS; i++) {
        ownGuard |= battle->guard[i];
    }
    unit = &battle->units[cmd->unit];
    core = &unit->core;
    move = cmd->move;

    if (move == COMMAND_BOSS_CHANGE) {
        u8 a;
        u8 b;
        s32 changes = Battle_GetBossChange(battle, MultiEnemy_GetFirstPart(core->species), 0);

        if (changes & BOSS_CHANGE_RESISTANCES) {
            cmd->move = COMMAND_BOSS_CHANGE;
            /* shuffle the eight resistances: 16 times two of them change places */
            for (i = 0; i < 16; i++) {
                s16 old;

                a = BattleRand(0x100) & 7;
                b = BattleRand(0x100) & 7;
                old = core->stats[STAT_RESIST + a][STAT_BASE];
                core->stats[STAT_RESIST + a][STAT_BASE] = core->stats[STAT_RESIST + b][STAT_BASE];
                core->stats[STAT_RESIST + b][STAT_BASE] = old;
            }
        }
        if (changes & BOSS_CHANGE_ATTACK) {
            core->stats[STAT_ATTACK][STAT_BASE] += core->stats[STAT_ATTACK][STAT_BASE] / 10;
        }
        if (changes & BOSS_CHANGE_DEFENSE) {
            core->stats[STAT_DEFENSE][STAT_BASE] += core->stats[STAT_DEFENSE][STAT_BASE] / 10;
        }
        if (changes & BOSS_CHANGE_SPIRIT) {
            core->stats[STAT_SPIRIT][STAT_BASE] += core->stats[STAT_SPIRIT][STAT_BASE] / 10;
        }
        cmd->move = COMMAND_BOSS_CHANGE;
        res->move = cmd->move;
        return;
    }
    if (move == COMMAND_FLEE) {
        if (unitIndex <= BATTLE_LAST_OWN) {
            if (Battle_FlagSet(BATTLE_FLAG_NO_ESCAPE | BATTLE_FLAG_NOT_RANDOM)) {
                res->hits[0][0].result = HIT_ESCAPE_FAILED;
                return;
            }
            if (Battle_TryEscape(battle, unitIndex) == TRUE) {
                res->hits[0][0].result = HIT_ESCAPED;
                return;
            }
            res->hits[0][0].result = HIT_ESCAPE_FAILED;
            return;
        }
        res->hits[0][0].result = HIT_ESCAPED;
        return;
    }
    if (move == COMMAND_GUARD) {
        if (Battle_FlagClear(BATTLE_FLAG_LINK)) {
            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (battle->guardUnit[i] == NOBODY_GUARDS) {
                    battle->guard[i] = cmd->guardPositions;
                    battle->guardUnit[i] = cmd->unit;
                    return;
                }
            }
            return;
        }
        if (unitIndex <= BATTLE_LAST_OWN) {
            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (battle->guardUnit[i] == NOBODY_GUARDS) {
                    battle->guard[i] = cmd->guardPositions;
                    battle->guardUnit[i] = cmd->unit;
                    return;
                }
            }
            return;
        }
        for (i = BATTLE_FIRST_ENEMY; i < BATTLE_FIRST_ENEMY + BATTLE_COLUMNS; i++) {
            if (battle->guardUnit[i] == NOBODY_GUARDS) {
                battle->guard[i] = cmd->guardPositions;
                battle->guardUnit[i] = cmd->unit;
                return;
            }
        }
        return;
    }
    if (move == COMMAND_SURRENDER) {
        BattleUnit *loser;

        /* of the six places on each side the last one is left out */
        if (unitIndex <= BATTLE_LAST_OWN) {
            loser = &battle->units[0];
            for (j = 0; j < BATTLE_LAST_OWN; j++, loser++) {
                if (loser->core.hp != 0) {
                    loser->core.hp = 0;
                }
            }
            return;
        }
        for (j = BATTLE_FIRST_ENEMY, loser = &battle->units[j]; j < BATTLE_LAST_ENEMY; j++, loser++) {
            if (loser->core.hp != 0) {
                loser->core.hp = 0;
            }
        }
        return;
    }
    if (move >= COMMAND_CONFUSED && move <= COMMAND_WILD) {
        return;
    }

    if (!(move & COMMAND_ITEM)) {
        unit = &battle->units[cmd->unit]; /* set already above; without this line the bytes differ */
        isEnemy = cmd->unit > BATTLE_LAST_OWN;
        if (unit->core.maxMp > 0) {
            moveData = Move_GetRecord(move);
            unit->core.mp -= Battle_MpCostAfterTraits(battle, cmd->unit, moveData->mpCost);
            core = &unit->core;
            for (i = 0; i < UNIT_MOVES; i++) {
                if (core->moves[i].id != -1) {
                    if (((MoveData *)Move_GetRecord(core->moves[i].id))->mpCost <= unit->core.mp) {
                        core->moves[i].noMp = 0;
                    } else {
                        core->moves[i].noMp = 1;
                    }
                }
            }
        }
        moveData = Move_GetRecord(cmd->move);
        gBattleHitState[HIT_STATE_IS_WIDE] = 0;
        if (moveData->range4 + moveData->range3 + moveData->range2 + moveData->range1 + moveData->range0 > 1) {
            gBattleHitState[HIT_STATE_IS_WIDE]++;
        }

        if (moveData->kind == MOVE_ATTACK) {
            /* ---- attack moves ---- */
            u8 level;
            float base;
            u8 element;

            gBattleHitState[HIT_STATE_IS_ATTACK] = 1;
            gBattleHitState[HIT_STATE_ATTACKER_HP] = unit->core.hp;
            if (battle->isMultiEnemy == 1) {
                BattleUnit *part = &battle->units[BATTLE_FIRST_ENEMY];

                for (ii = BATTLE_FIRST_ENEMY; ii <= BATTLE_LAST_ENEMY; part++, ii++) {
                    if (part->slot != -1 && part->core.species == MultiEnemy_GetFirstPart(part->core.species)) {
                        gBattleHitState[HIT_STATE_ATTACKER_HP] = part->core.hp;
                        break;
                    }
                }
            }
            base = (float)(unit->core.stats[STAT_ATTACK][STAT_BASE] +
                           unit->core.stats[STAT_ATTACK][STAT_BUFF] +
                           unit->core.stats[STAT_ATTACK][STAT_FORMATION]) +
                   0.75f * (float)(unit->core.stats[STAT_SPIRIT][STAT_BASE] +
                                   unit->core.stats[STAT_SPIRIT][STAT_BUFF] +
                                   unit->core.stats[STAT_SPIRIT][STAT_FORMATION]);
            if (Battle_FlagSet(BATTLE_FLAG_LINK)) {
                base *= 1.2f;
            }
            level = unit->core.level;
            strength = base * (1.0f + (float)level / 400.0f) / 4.0f;
            strength = strength * (2.0f + (float)moveData->effects[0].value / 14.0f);

            criticalChance = unit->core.critBonus + moveData->crit;
            flatDamage = unit->core.flatDamage;
            accuracy = (unit->core.stats[STAT_ACCURACY][STAT_BASE] + unit->core.stats[STAT_ACCURACY][STAT_BUFF] + moveData->accuracy) * 10;
            accuracy += level * 10 / 5;
            element = moveData->element;
            resultIndex = 0;
            for (t = 0; t < ACTION_TARGETS; t++) {
                u8 otherElement;    /* number of the element without ELEMENT_HOLY */

                gBattleHitState[HIT_STATE_HITS] = 0;
                gBattleHitState[HIT_STATE_COUNTER] = 0;
                if (cmd->targets[t] == 0) {
                    return;
                }
                res->hpDrain[resultIndex] = 0;
                res->mpDrain[resultIndex] = 0;
                res->counterDamage[resultIndex] = 0;
                for (i = 0; i < HIT_UNITS; i++) {
                    res->counterUnits[resultIndex][i] = -1;
                }
                if (isEnemy == 0) {
                    count = 6;
                } else {
                    count = 3;
                }
                hitIndex = 0;
            retry:
                for (jj = 0; jj < count; jj++) {
                    u8 mask;

                    if (isEnemy == 0) {
                        targetIndex = battle->formation[1][jj];
                    } else {
                        targetIndex = battle->formation[0][jj];
                    }
                    if (targetIndex == -1) {
                        continue;
                    }
                    target = &battle->units[targetIndex];
                    if (target->slot == -1) {
                        continue;
                    }
                    targetCore = &target->core;
                    isHit = FALSE;
                    mask = cmd->targets[t];
                    if (target->position & mask) {
                        if (isEnemy == 0 && battle->isMultiEnemy == 1) {
                            BattleUnit *part = &battle->units[BATTLE_FIRST_ENEMY];

                            for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; part++, i++) {
                                if (part->slot != -1 && part->core.species == MultiEnemy_GetFirstPart(part->core.species)) {
                                    if (part->core.hp > 0) {
                                        isHit = TRUE;
                                    }
                                    break;
                                }
                            }
                        } else if (targetCore->hp > 0) {
                            isHit = TRUE;
                        } else if (mask == POSITION_FIRST || mask == POSITION_FIRST >> 1 || mask == POSITION_FIRST >> 2 ||
                                   mask == POSITION_FIRST >> 3 || mask == POSITION_LAST) {
                            /* a single target that has fallen: take the next one of the command, or anybody who still stands */
                            s32 next;

                            for (next = t; next < ACTION_TARGETS; next++) {
                                u8 nextMask = cmd->targets[t + next];

                                if (nextMask == 0) {
                                    break;
                                }
                                if (mask != nextMask) {
                                    cmd->targets[t] = nextMask;
                                    goto retry;
                                }
                            }
                            if (isEnemy == 0) {
                                for (i = 0; i < count; i++) {
                                    s32 other = battle->formation[1][i];
                                    if (other != -1 && battle->units[other].slot != -1 && battle->units[other].core.hp > 0) {
                                        cmd->targets[t] = battle->units[other].position;
                                        goto retry;
                                    }
                                }
                            } else {
                                for (i = 0; i < count; i++) {
                                    s32 other = battle->formation[0][i];
                                    if (other != -1 && battle->units[other].slot != -1 && battle->units[other].core.hp > 0) {
                                        cmd->targets[t] = battle->units[other].position;
                                        goto retry;
                                    }
                                }
                            }
                        } else {
                            /* several columns: nobody there stands any more = stop */
                            ailment = 0;
                            if (isEnemy == 0) {
                                for (i = 0; i < count; i++) {
                                    s32 other = battle->formation[1][i];
                                    if (battle->units[other].core.hp > 0 && (mask & battle->units[other].position)) {
                                        ailment++;
                                    }
                                }
                                if (ailment != 0) {
                                    /* empty in the ROM too: there the branch is this way round, below the other */
                                } else {
                                    break;
                                }
                            } else {
                                for (i = 0; i < count; i++) {
                                    s32 other = battle->formation[0][i];
                                    if (battle->units[other].core.hp > 0 && (mask & battle->units[other].position)) {
                                        ailment++;
                                    }
                                }
                                if (ailment == 0) {
                                    break;
                                }
                            }
                        }
                    }
                    if (targetCore->ailment == AILMENT_DEATH) {
                        targetCore->ailmentTurns = 0;
                        targetCore->poisonDamage = 0;
                        isHit = FALSE;
                    }
                    if (isHit != TRUE) {
                        continue;
                    }
                    hit = &res->hits[resultIndex][hitIndex];
                    hit->slot = target->slot;
                    chance = (targetCore->stats[STAT_EVADE][STAT_BASE] + targetCore->stats[STAT_EVADE][STAT_BUFF]) * 10;
                    chance += unit->core.level * 10 / 5;
                    chance = accuracy * (1000 - chance) / 1000;
                    elementBit = 1 << moveData->element;
                    if (Battle_ElemMatch(((Species *)Species_GetRecord(unit->core.species))->elements, elementBit)) {
                        chance += 20;
                    }
                    if ((u8)Battle_Roll(chance, 1000) == TRUE) {
                        float defense;
                        float defenseFactor;

                        defense = (float)(targetCore->stats[STAT_DEFENSE][STAT_BASE] +
                                          targetCore->stats[STAT_DEFENSE][STAT_BUFF] +
                                          targetCore->stats[STAT_DEFENSE][STAT_FORMATION]) +
                                  (float)(targetCore->stats[STAT_SPIRIT][STAT_BASE] +
                                          targetCore->stats[STAT_SPIRIT][STAT_BUFF] +
                                          targetCore->stats[STAT_SPIRIT][STAT_FORMATION]) / 2.0f;
                        defenseFactor = (float)moveData->effects[0].value / 64.0f;
                        defenseFactor += 0.4f;
                        damage = (s32)(strength - defense * defenseFactor);
                        elementBit = 1 << moveData->element;
                        if (Battle_ElemMatch(((Species *)Species_GetRecord(unit->core.species))->elements, elementBit)) {
                            damage = damage * 115 / 100;
                        }
                        damage -= damage * ((targetCore->stats[element + STAT_RESIST][STAT_BASE] +
                                             targetCore->stats[element + STAT_RESIST][STAT_BUFF] - 500) * 100 / 1000) / 100;
                        if (damage < 0) {
                            damage = 1;
                        }
                        damage -= Battle_ElementTraitReduction(battle, targetIndex, moveData->element, damage);
                        bonus = 0;
                        if (flatDamage != 0) {
                            bonus += flatDamage;
                        }
                        elementBit = 1 << moveData->element;
                        if (Battle_ElemMatch(((Species *)Species_GetRecord(unit->core.species))->elements, elementBit)) {
                            criticalChance += 5;
                        }
                        if (Battle_Roll(criticalChance, 100) == TRUE) {
                            hit->result = HIT_CRITICAL;
                            bonus += damage / 2;
                        } else {
                            hit->result = HIT_NORMAL;
                            if (isEnemy == 0) {
                                if (target->position & enemyGuard) {
                                    damage /= 2;
                                }
                            } else {
                                if (target->position & ownGuard) {
                                    damage /= 2;
                                }
                            }
                        }
                        damage += bonus + (damage * (BattleRand(11) + 95) / 100 - damage);
                        if (damage <= 0) {
                            damage = 1;
                        }
                        if (damage > MAX_HP_MP) {
                            damage = MAX_HP_MP;
                        }
                        if (moveData->effects[0].type == MOVE_EFFECT_DRAIN_HP || moveData->effects[1].type == MOVE_EFFECT_DRAIN_HP) {
                            if (moveData->effects[0].type == MOVE_EFFECT_DRAIN_HP) {
                                s32 drained = damage * moveData->effects[0].value / 100;
                                s32 hp = targetCore->hp;
                                if (hp < drained) {
                                    drained = hp;
                                }
                                res->hpDrain[resultIndex] += drained;
                            } else {
                                s32 drained = damage * moveData->effects[1].value / 100;
                                s32 hp = targetCore->hp;
                                if (hp < drained) {
                                    drained = hp;
                                }
                                res->hpDrain[resultIndex] += drained;
                            }
                        } else if (moveData->effects[0].type == MOVE_EFFECT_DRAIN_MP || moveData->effects[1].type == MOVE_EFFECT_DRAIN_MP) {
                            if (moveData->effects[0].type == MOVE_EFFECT_DRAIN_MP) {
                                s32 drained = damage * moveData->effects[0].value / 100;
                                s32 mp = targetCore->mp;
                                if (mp >= 0 && mp < drained) {
                                    drained = mp;
                                }
                                res->mpDrain[resultIndex] += drained;
                            } else {
                                s32 drained = damage * moveData->effects[1].value / 100;
                                s32 mp = targetCore->mp;
                                if (mp >= 0 && mp < drained) {
                                    drained = mp;
                                }
                                res->mpDrain[resultIndex] += drained;
                            }
                        }
                        hit->hpDelta = -damage;
                        if (targetIndex >= BATTLE_FIRST_ENEMY && battle->isMultiEnemy == 1) {
                            BattleUnit *part = &battle->units[BATTLE_FIRST_ENEMY];

                            for (ii = BATTLE_FIRST_ENEMY; ii <= BATTLE_LAST_ENEMY; part++, ii++) {
                                if (part->slot != -1 && part->core.species == MultiEnemy_GetFirstPart(part->core.species)) {
                                    targetHp = part->core.hp;
                                    break;
                                }
                            }
                        } else {
                            targetHp = targetCore->hp;
                        }
                        if (damage + res->hpDrain[resultIndex] < targetHp) {
                            u8 unusedE;

                            if (targetCore->ailment == AILMENT_SLEEP) {
                                hit->cured = AILMENT_SLEEP;
                            }
                            if (targetCore->buff == BUFF_COUNTER && Battle_Roll(50, 100) == TRUE) {
                                s32 returned = damage * targetCore->buffValue / 100;

                                if (returned <= 0) {
                                    returned = 1;
                                }
                                res->counterDamage[resultIndex] -= returned;
                                gBattleHitState[HIT_STATE_COUNTER] = res->counterDamage[resultIndex] < 0
                                                                         ? -res->counterDamage[resultIndex]
                                                                         : res->counterDamage[resultIndex];
                                for (i = 0; i < HIT_UNITS; i++) {
                                    if (res->counterUnits[resultIndex][i] == -1) {
                                        res->counterUnits[resultIndex][i] = targetIndex;
                                        break;
                                    }
                                }
                            }
                            damage = 0;
                            if ((moveData->effects[0].type >= MOVE_EFFECT_RESIST_OWN && moveData->effects[0].type <= MOVE_EFFECT_SPEED) ||
                                moveData->effects[0].type >= MOVE_EFFECT_RESIST_HOLY ||
                                (moveData->effects[1].type >= MOVE_EFFECT_RESIST_OWN && moveData->effects[1].type <= MOVE_EFFECT_SPEED) ||
                                moveData->effects[1].type >= MOVE_EFFECT_RESIST_HOLY) {
                                u8 buffEffect = 0;
                                u8 e;

                                buff = BUFF_NONE;
                                for (e = 0; e < 2; e++) {
                                    if (moveData->effects[e].type == MOVE_EFFECT_ATTACK) {
                                        buffEffect = e;
                                        stat = targetCore->stats[STAT_ATTACK][STAT_BASE];
                                        if (moveData->effects[e].value > 0) {
                                            buff = BUFF_ATTACK_UP;
                                        } else {
                                            buff = BUFF_ATTACK_DOWN;
                                        }
                                        turns = moveData->duration;
                                        damage = 100;
                                        break;
                                    } else if (moveData->effects[e].type == MOVE_EFFECT_DEFENSE) {
                                        buffEffect = e;
                                        stat = targetCore->stats[STAT_DEFENSE][STAT_BASE];
                                        if (moveData->effects[e].value > 0) {
                                            buff = BUFF_DEFENSE_UP;
                                        } else {
                                            buff = BUFF_DEFENSE_DOWN;
                                        }
                                        turns = moveData->duration;
                                        damage = 100;
                                        break;
                                    } else if (moveData->effects[e].type == MOVE_EFFECT_SPIRIT) {
                                        buffEffect = e;
                                        stat = targetCore->stats[STAT_SPIRIT][STAT_BASE];
                                        if (moveData->effects[e].value > 0) {
                                            buff = BUFF_SPIRIT_UP;
                                        } else {
                                            buff = BUFF_SPIRIT_DOWN;
                                        }
                                        turns = moveData->duration;
                                        damage = 100;
                                        break;
                                    } else if (moveData->effects[e].type == MOVE_EFFECT_SPEED) {
                                        buffEffect = e;
                                        stat = targetCore->stats[STAT_SPEED][STAT_BASE];
                                        if (moveData->effects[e].value > 0) {
                                            buff = BUFF_SPEED_UP;
                                        } else {
                                            buff = BUFF_SPEED_DOWN;
                                        }
                                        turns = moveData->duration;
                                        damage = 100;
                                        break;
                                    } else if (moveData->effects[e].type == MOVE_EFFECT_RESIST_OWN) {
                                        buffEffect = e;
                                        turns = moveData->duration;
                                        otherElement = element - 1;
                                        if (moveData->effects[e].value > 0) {
                                            buff = otherElement * 2 + BUFF_RESIST_DARK_UP;
                                        } else {
                                            buff = otherElement * 2 + BUFF_RESIST_DARK_DOWN;
                                        }
                                        stat = targetCore->stats[otherElement + (STAT_RESIST + ELEMENT_DARK)][STAT_BASE];
                                        damage = 100;
                                        break;
                                    } else if (moveData->effects[e].type >= MOVE_EFFECT_RESIST_HOLY) {
                                        switch (moveData->effects[e].type) {
                                        case MOVE_EFFECT_RESIST_HOLY:
                                            stat = targetCore->stats[STAT_RESIST + ELEMENT_HOLY][STAT_BASE];
                                            turns = moveData->duration;
                                            if (moveData->effects[e].value > 0) {
                                                buff = BUFF_RESIST_HOLY_UP;
                                            } else {
                                                buff = BUFF_RESIST_HOLY_DOWN;
                                            }
                                            damage = 100;
                                            buffEffect = e;
                                            break;
                                        case MOVE_EFFECT_RESIST_FIRE:
                                            stat = targetCore->stats[STAT_RESIST + ELEMENT_FIRE][STAT_BASE];
                                            turns = moveData->duration;
                                            if (moveData->effects[e].value > 0) {
                                                buff = BUFF_RESIST_FIRE_UP;
                                            } else {
                                                buff = BUFF_RESIST_FIRE_DOWN;
                                            }
                                            damage = 100;
                                            buffEffect = e;
                                            break;
                                        case MOVE_EFFECT_RESIST_WATER:
                                            stat = targetCore->stats[STAT_RESIST + ELEMENT_WATER][STAT_BASE];
                                            turns = moveData->duration;
                                            if (moveData->effects[e].value > 0) {
                                                buff = BUFF_RESIST_WATER_UP;
                                            } else {
                                                buff = BUFF_RESIST_WATER_DOWN;
                                            }
                                            damage = 100;
                                            buffEffect = e;
                                            break;
                                        case MOVE_EFFECT_RESIST_WIND:
                                            stat = targetCore->stats[STAT_RESIST + ELEMENT_WIND][STAT_BASE];
                                            turns = moveData->duration;
                                            if (moveData->effects[e].value > 0) {
                                                buff = BUFF_RESIST_WIND_UP;
                                            } else {
                                                buff = BUFF_RESIST_WIND_DOWN;
                                            }
                                            damage = 100;
                                            buffEffect = e;
                                            break;
                                        case MOVE_EFFECT_RESIST_DARK:
                                            stat = targetCore->stats[STAT_RESIST + ELEMENT_DARK][STAT_BASE];
                                            turns = moveData->duration;
                                            if (moveData->effects[e].value > 0) {
                                                buff = BUFF_RESIST_DARK_UP;
                                            } else {
                                                buff = BUFF_RESIST_DARK_DOWN;
                                            }
                                            damage = 100;
                                            buffEffect = e;
                                            break;
                                        case MOVE_EFFECT_RESIST_EARTH:
                                            stat = targetCore->stats[STAT_RESIST + ELEMENT_EARTH][STAT_BASE];
                                            turns = moveData->duration;
                                            if (moveData->effects[e].value > 0) {
                                                buff = BUFF_RESIST_EARTH_UP;
                                            } else {
                                                buff = BUFF_RESIST_EARTH_DOWN;
                                            }
                                            damage = 100;
                                            buffEffect = e;
                                            break;
                                        case MOVE_EFFECT_RESIST_STEEL:
                                            stat = targetCore->stats[STAT_RESIST + ELEMENT_STEEL][STAT_BASE];
                                            turns = moveData->duration;
                                            if (moveData->effects[e].value > 0) {
                                                buff = BUFF_RESIST_STEEL_UP;
                                            } else {
                                                buff = BUFF_RESIST_STEEL_DOWN;
                                            }
                                            damage = 100;
                                            buffEffect = e;
                                            break;
                                        case MOVE_EFFECT_RESIST_THUNDER:
                                            stat = targetCore->stats[STAT_RESIST + ELEMENT_THUNDER][STAT_BASE];
                                            turns = moveData->duration;
                                            if (moveData->effects[e].value > 0) {
                                                buff = BUFF_RESIST_THUNDER_UP;
                                            } else {
                                                buff = BUFF_RESIST_THUNDER_DOWN;
                                            }
                                            damage = 100;
                                            buffEffect = e;
                                            break;
                                        }
                                    }
                                }
                                if (buffEffect == 0) {
                                    if (Battle_Roll(damage, 100) == TRUE) {
                                        if (moveData->effects[0].isPercent == 0) {
                                            stat = moveData->effects[0].value;
                                        } else {
                                            stat = stat * moveData->effects[0].value / 100;
                                        }
                                        hit->buff = buff;
                                        hit->buffValue = stat;
                                        hit->buffTurns = turns;
                                        Battle_ApplyHit(targetCore, hit);
                                        if (hitIndex < 11 && res->hits[resultIndex][hitIndex].slot != -1) {
                                            hitIndex++;
                                        }
                                        hit = &res->hits[resultIndex][hitIndex];
                                    }
                                } else {
                                    if (Battle_Roll(damage, 100) == TRUE) {
                                        if (moveData->effects[1].isPercent == 0) {
                                            stat = moveData->effects[1].value;
                                        } else {
                                            stat = stat * moveData->effects[1].value / 100;
                                        }
                                        hit->buff = buff;
                                        hit->buffValue = stat;
                                        hit->buffTurns = turns;
                                        Battle_ApplyHit(targetCore, hit);
                                        if (hitIndex < 11 && res->hits[resultIndex][hitIndex].slot != -1) {
                                            hitIndex++;
                                        }
                                        hit = &res->hits[resultIndex][hitIndex];
                                    }
                                }
                            } else {
                                u8 e = 0;

                                ailment = AILMENT_NONE;
                                damage = 0;
                                for (; e < 2; e++) {
                                    if (moveData->effects[e].type == MOVE_EFFECT_PARALYSIS) {
                                        ailment = AILMENT_PARALYSIS;
                                        if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_PARALYSIS) == TRUE ||
                                            Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                            damage = 0;
                                        } else {
                                            damage = moveData->effects[e].value - targetCore->ailmentResist[AILMENT_PARALYSIS];
                                        }
                                        turns = moveData->duration;
                                        if (targetCore->ailment != AILMENT_NONE && targetCore->ailment != AILMENT_PARALYSIS) {
                                            damage = 0;
                                        }
                                        break;
                                    } else if (moveData->effects[e].type == MOVE_EFFECT_CONFUSION) {
                                        ailment = AILMENT_CONFUSION;
                                        if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_CONFUSION) == TRUE ||
                                            Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                            damage = 0;
                                        } else {
                                            damage = moveData->effects[e].value - targetCore->ailmentResist[AILMENT_CONFUSION];
                                        }
                                        turns = moveData->duration;
                                        if (targetCore->ailment != AILMENT_NONE && targetCore->ailment != AILMENT_CONFUSION) {
                                            damage = 0;
                                        }
                                        break;
                                    } else if (moveData->effects[e].type == MOVE_EFFECT_POISON) {
                                        ailment = AILMENT_POISON;
                                        if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_POISON) == TRUE ||
                                            Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                            damage = 0;
                                        } else {
                                            damage = moveData->effects[e].value - targetCore->ailmentResist[AILMENT_POISON];
                                        }
                                        turns = moveData->duration;
                                        break;
                                    } else if (moveData->effects[e].type == MOVE_EFFECT_SLEEP) {
                                        ailment = AILMENT_SLEEP;
                                        if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_SLEEP) == TRUE ||
                                            Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                            damage = 0;
                                        } else {
                                            damage = moveData->effects[e].value - targetCore->ailmentResist[AILMENT_SLEEP];
                                        }
                                        turns = moveData->duration;
                                        if (targetCore->ailment != AILMENT_NONE && targetCore->ailment != AILMENT_SLEEP) {
                                            damage = 0;
                                        }
                                        break;
                                    } else if (moveData->effects[e].type == MOVE_EFFECT_DEATH) {
                                        ailment = AILMENT_DEATH;
                                        if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                            damage = 0;
                                        } else {
                                            damage = moveData->effects[e].value - targetCore->ailmentResist[AILMENT_DEATH];
                                        }
                                        turns = moveData->duration;
                                        break;
                                    }
                                }
                                if (Battle_Roll(damage, 1000) == TRUE) {
                                    hit->ailment = ailment;
                                    hit->ailmentTurns = Battle_AilmentTurnsAfterTraits(battle, cmd->unit, turns);
                                    if (ailment == AILMENT_POISON) {
                                        hit->poisonDamage = -(targetCore->maxHp * 10 / 100);
                                        if (hit->poisonDamage == 0) {
                                            hit->poisonDamage = -1;
                                        }
                                    }
                                    Battle_ApplyHit(targetCore, hit);
                                    if (hitIndex < 11 && res->hits[resultIndex][hitIndex].slot != -1) {
                                        hitIndex++;
                                    }
                                    hit = &res->hits[resultIndex][hitIndex];
                                }
                            }
                            if (targetCore->ailment == AILMENT_NONE && hit->ailment == AILMENT_NONE) {
                                s32 stunChance;

                                if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_STUN) == TRUE ||
                                    Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                    stunChance = 0;
                                } else {
                                    stunChance = moveData->stunChance - targetCore->ailmentResist[AILMENT_STUN];
                                }
                                if (Battle_Roll(stunChance, 100) == TRUE) {
                                    for (i = 0; i < TURN_RING; i++) {
                                        if (targetIndex == battle->turns[i].unit) {
                                            hit->ailment = AILMENT_STUN;
                                            break;
                                        }
                                    }
                                    Battle_ApplyHit(targetCore, hit);
                                    if (hitIndex < 11 && res->hits[resultIndex][hitIndex].slot != -1) {
                                        hitIndex++;
                                    }
                                    hit = &res->hits[resultIndex][hitIndex];
                                }
                            }
                        }
                    } else {
                        hit->result = HIT_MISSED;
                        hit->hpDelta = 0;
                        hit->mpDelta = 0;
                        hit->mpHealed = 0;
                        hit->ailment = AILMENT_NONE;
                        hit->cured = AILMENT_NONE;
                    }
                    Battle_ApplyHit(targetCore, hit);
                    if (hitIndex < 10) {
                        hitIndex++;
                    }
                }
                if (hitIndex != 0) {
                    res->targets[resultIndex] = cmd->targets[t];
                    resultIndex++;
                }
            }
        } else {
            /* ---- status and support moves ---- */
            userSpirit = unit->core.stats[STAT_SPIRIT][STAT_BASE] +
                         unit->core.stats[STAT_SPIRIT][STAT_BUFF] +
                         unit->core.stats[STAT_SPIRIT][STAT_FORMATION];
            if (isEnemy == 0) {
                if (cmd->targets[0] & TARGET_OWN_SIDE) {
                    count = 3;
                } else {
                    count = 6;
                }
            } else {
                if (cmd->targets[0] & TARGET_OWN_SIDE) {
                    count = 6;
                } else {
                    count = 3;
                }
            }
            hitIndex = 0;
            res->targets[0] = cmd->targets[0];
            for (t = 0; t < count; t++) {
                s32 targetIndex;
                BattleUnit *target;
                BOOL isHit;
                BattleHit *hit;
                s32 e;

                if (count == 3) {
                    targetIndex = battle->formation[0][t];
                } else {
                    targetIndex = battle->formation[1][t];
                }
                if (targetIndex == -1) {
                    continue;
                }
                target = &battle->units[targetIndex];
                if (target->slot == -1) {
                    continue;
                }
                if (!(cmd->targets[0] & target->position)) {
                    continue;
                }
                isHit = FALSE;
                if (moveData->effects[0].type != MOVE_EFFECT_REVIVE) {
                    if (target->core.hp > 0 || target->core.maxHp < 0) {
                        isHit = TRUE;
                    }
                } else {
                    if (target->core.ailment == AILMENT_DEATH) {
                        isHit = TRUE;
                    }
                }
                if (!isHit) {
                    continue;
                }
                hit = &res->hits[0][hitIndex];
                hit->slot = target->slot;
                hit->hpDelta = 0;
                hit->mpDelta = 0;
                hit->mpHealed = 0;
                hit->cured = AILMENT_NONE;
                targetSpirit = target->core.stats[STAT_SPIRIT][STAT_BASE] +
                               target->core.stats[STAT_SPIRIT][STAT_BUFF] +
                               target->core.stats[STAT_SPIRIT][STAT_FORMATION];
                for (e = 0; e < 2; e++) {
                    u8 type = moveData->effects[e].type;

                    if ((type >= MOVE_EFFECT_RESIST_OWN && type <= MOVE_EFFECT_COUNTER) ||
                        (type >= MOVE_EFFECT_RESIST_HOLY && type <= MOVE_EFFECT_RESIST_THUNDER) || type == MOVE_EFFECT_RESIST_ALL) {
                        if (type == MOVE_EFFECT_ATTACK) {
                            if (moveData->effects[e].value > 0) {
                                hit->buff = BUFF_ATTACK_UP;
                            } else {
                                hit->buff = BUFF_ATTACK_DOWN;
                            }
                            stat = target->core.stats[STAT_ATTACK][STAT_BASE];
                        } else if (type == MOVE_EFFECT_DEFENSE) {
                            if (moveData->effects[e].value > 0) {
                                hit->buff = BUFF_DEFENSE_UP;
                            } else {
                                hit->buff = BUFF_DEFENSE_DOWN;
                            }
                            stat = target->core.stats[STAT_DEFENSE][STAT_BASE];
                        } else if (type == MOVE_EFFECT_SPIRIT) {
                            if (moveData->effects[e].value > 0) {
                                hit->buff = BUFF_SPIRIT_UP;
                            } else {
                                hit->buff = BUFF_SPIRIT_DOWN;
                            }
                            stat = target->core.stats[STAT_SPIRIT][STAT_BASE];
                        } else if (type == MOVE_EFFECT_SPEED) {
                            if (moveData->effects[e].value > 0) {
                                hit->buff = BUFF_SPEED_UP;
                            } else {
                                hit->buff = BUFF_SPEED_DOWN;
                            }
                            stat = target->core.stats[STAT_SPEED][STAT_BASE];
                        } else if (type == MOVE_EFFECT_RESIST_ALL) {
                            if (moveData->effects[e].value > 0) {
                                hit->buff = BUFF_RESIST_ALL_UP;
                            } else {
                                hit->buff = BUFF_RESIST_ALL_DOWN;
                            }
                        } else if (type >= MOVE_EFFECT_RESIST_HOLY && type <= MOVE_EFFECT_RESIST_THUNDER) {
                            if (moveData->effects[e].value > 0) {
                                switch (type) {
                                case MOVE_EFFECT_RESIST_HOLY:
                                    hit->buff = BUFF_RESIST_HOLY_UP;
                                    break;
                                case MOVE_EFFECT_RESIST_FIRE:
                                    hit->buff = BUFF_RESIST_FIRE_UP;
                                    break;
                                case MOVE_EFFECT_RESIST_WATER:
                                    hit->buff = BUFF_RESIST_WATER_UP;
                                    break;
                                case MOVE_EFFECT_RESIST_WIND:
                                    hit->buff = BUFF_RESIST_WIND_UP;
                                    break;
                                case MOVE_EFFECT_RESIST_DARK:
                                    hit->buff = BUFF_RESIST_DARK_UP;
                                    break;
                                case MOVE_EFFECT_RESIST_EARTH:
                                    hit->buff = BUFF_RESIST_EARTH_UP;
                                    break;
                                case MOVE_EFFECT_RESIST_STEEL:
                                    hit->buff = BUFF_RESIST_STEEL_UP;
                                    break;
                                case MOVE_EFFECT_RESIST_THUNDER:
                                    hit->buff = BUFF_RESIST_THUNDER_UP;
                                    break;
                                }
                            } else {
                                switch (type) {
                                case MOVE_EFFECT_RESIST_HOLY:
                                    hit->buff = BUFF_RESIST_HOLY_DOWN;
                                    break;
                                case MOVE_EFFECT_RESIST_FIRE:
                                    hit->buff = BUFF_RESIST_FIRE_DOWN;
                                    break;
                                case MOVE_EFFECT_RESIST_WATER:
                                    hit->buff = BUFF_RESIST_WATER_DOWN;
                                    break;
                                case MOVE_EFFECT_RESIST_WIND:
                                    hit->buff = BUFF_RESIST_WIND_DOWN;
                                    break;
                                case MOVE_EFFECT_RESIST_DARK:
                                    hit->buff = BUFF_RESIST_DARK_DOWN;
                                    break;
                                case MOVE_EFFECT_RESIST_EARTH:
                                    hit->buff = BUFF_RESIST_EARTH_DOWN;
                                    break;
                                case MOVE_EFFECT_RESIST_STEEL:
                                    hit->buff = BUFF_RESIST_STEEL_DOWN;
                                    break;
                                case MOVE_EFFECT_RESIST_THUNDER:
                                    hit->buff = BUFF_RESIST_THUNDER_DOWN;
                                    break;
                                }
                            }
                        } else if (type == MOVE_EFFECT_COUNTER) {
                            hit->buff = BUFF_COUNTER;
                        }
                        if (cmd->targets[0] & TARGET_OWN_SIDE) {
                            chance = 101;
                        } else {
                            chance = (userSpirit + unit->core.level * 5) * 101 / (targetSpirit + target->core.level * 5);
                        }
                        if (Battle_Roll(chance, 100) == TRUE) {
                            hit->buffValue = moveData->effects[e].isPercent != 0
                                                 ? stat * moveData->effects[e].value / 100
                                                 : moveData->effects[e].value;
                            hit->buffTurns = moveData->duration;
                            hit->result = HIT_STATUS;
                        } else {
                            hit->result = HIT_STATUS_FAILED;
                        }
                    } else if (type >= MOVE_EFFECT_DEATH && type <= MOVE_EFFECT_SLEEP) {
                        isImmune = FALSE;
                        if (type == MOVE_EFFECT_PARALYSIS) {
                            ailment = AILMENT_PARALYSIS;
                            if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_PARALYSIS) == TRUE ||
                                Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                damage = 0;
                                isImmune = TRUE;
                            } else {
                                damage = target->core.ailmentResist[AILMENT_PARALYSIS];
                            }
                            if (target->core.ailment != AILMENT_NONE && target->core.ailment != AILMENT_PARALYSIS) {
                                damage = 0;
                                isImmune = TRUE;
                            }
                        } else if (type == MOVE_EFFECT_CONFUSION) {
                            ailment = AILMENT_CONFUSION;
                            if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_CONFUSION) == TRUE ||
                                Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                damage = 0;
                                isImmune = TRUE;
                            } else {
                                damage = target->core.ailmentResist[AILMENT_CONFUSION];
                            }
                            if (target->core.ailment != AILMENT_NONE && target->core.ailment != AILMENT_CONFUSION) {
                                damage = 0;
                                isImmune = TRUE;
                            }
                        } else if (type == MOVE_EFFECT_POISON) {
                            ailment = AILMENT_POISON;
                            if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_POISON) == TRUE ||
                                Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                damage = 0;
                                isImmune = TRUE;
                            } else {
                                damage = target->core.ailmentResist[AILMENT_POISON];
                            }
                        } else if (type == MOVE_EFFECT_SLEEP) {
                            ailment = AILMENT_SLEEP;
                            if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_SLEEP) == TRUE ||
                                Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                damage = 0;
                                isImmune = TRUE;
                            } else {
                                damage = target->core.ailmentResist[AILMENT_SLEEP];
                            }
                            if (target->core.ailment != AILMENT_NONE && target->core.ailment != AILMENT_SLEEP) {
                                damage = 0;
                                isImmune = TRUE;
                            }
                        } else if (type == MOVE_EFFECT_DEATH) {
                            ailment = AILMENT_DEATH;
                            if (Battle_UnitHasTrait(battle, targetIndex, TRAIT_NO_AILMENTS) == TRUE) {
                                damage = 0;
                                isImmune = TRUE;
                            } else {
                                damage = target->core.ailmentResist[AILMENT_DEATH];
                            }
                        }
                        if (cmd->targets[0] & TARGET_OWN_SIDE) {
                            chance = 101;
                        } else if (isImmune) {
                            chance = 0;
                        } else {
                            chance = (userSpirit + unit->core.level * 5) * 100 / (targetSpirit + target->core.level * 5 + damage);
                        }
                        if (Battle_Roll(chance, 100) == TRUE && Battle_RollEff(moveData, e, 1000) == TRUE) {
                            hit->ailment = ailment;
                            hit->ailmentTurns = Battle_AilmentTurnsAfterTraits(battle, cmd->unit, moveData->duration);
                            hit->result = HIT_STATUS;
                            if (ailment == AILMENT_POISON) {
                                hit->poisonDamage = -(target->core.maxHp * 10 / 100);
                                if (hit->poisonDamage == 0) {
                                    hit->poisonDamage = -1;
                                }
                            } else if (ailment == AILMENT_DEATH) {
                                hit->hpDelta = -target->core.hp;
                            }
                        } else {
                            hit->result = HIT_STATUS_FAILED;
                        }
                    } else if (type == MOVE_EFFECT_HEAL_HP) {
                        s16 healed;
                        BattleUnit_ToDigimon(&unit->core, &userCopy);
                        BattleUnit_ToDigimon(&target->core, &targetCopy);
                        if (unit->core.maxMp > 0) {
                            userCopy.mp += Battle_MpCostAfterTraits(battle, cmd->unit, moveData->mpCost);
                        }
                        healed = Move_Heal(cmd->move, &userCopy, &targetCopy);
                        if (target->core.ailment == AILMENT_DEATH) {
                            hit->result = HIT_NO_EFFECT;
                        } else {
                            hit->result = HIT_HEALED;
                            hit->hpDelta = healed;
                        }
                    } else if (type == MOVE_EFFECT_GIVE_MP) {
                        s16 healed;
                        BattleUnit_ToDigimon(&unit->core, &userCopy);
                        BattleUnit_ToDigimon(&target->core, &targetCopy);
                        if (unit->core.maxMp > 0) {
                            userCopy.mp += Battle_MpCostAfterTraits(battle, cmd->unit, moveData->mpCost);
                        }
                        healed = Move_Heal(cmd->move, &userCopy, &targetCopy);
                        if (target->core.ailment == AILMENT_DEATH) {
                            hit->result = HIT_NO_EFFECT;
                        } else {
                            hit->result = HIT_HEALED;
                            hit->mpDelta = moveData->mpCost;
                            hit->mpHealed = healed;
                        }
                    } else if (type == MOVE_EFFECT_REVIVE) {
                        if (target->core.ailment != AILMENT_DEATH) {
                            hit->result = HIT_NO_EFFECT;
                        } else {
                            hit->cured = AILMENT_DEATH;
                            hit->result = HIT_HEALED;
                            target->core.ailment = AILMENT_NONE;
                        }
                    } else if (type == MOVE_EFFECT_CURE_POISON) {
                        if (target->core.ailment != AILMENT_POISON) {
                            hit->result = HIT_NO_EFFECT;
                        } else {
                            hit->cured = AILMENT_POISON;
                            hit->result = HIT_HEALED;
                        }
                    } else if (type == MOVE_EFFECT_CURE_ALL) {
                        if (target->core.ailment != AILMENT_NONE && target->core.ailment != AILMENT_DEATH) {
                            hit->cured = target->core.ailment;
                            hit->result = HIT_HEALED;
                        } else if (hit->result == HIT_NONE) {
                            hit->result = HIT_NO_EFFECT;
                        }
                    }
                }
                Battle_ApplyHit(&target->core, hit);
                hitIndex++;
            }
        }
    } else {
        /* ---- items: always for the units of the player ---- */
        BattleUnit *target;
        u16 item;
        s32 effects;
        BattleHit *hit;
        u8 oldAilment;

        item = move & ~COMMAND_ITEM;
        itemHits = res->hits[0];
        for (t = 0; t < ACTION_TARGETS; t++, itemHits += HITS_PER_TARGET) {
            s32 jj;
            u8 hitIndex;

            if (cmd->targets[t] == 0) {
                break;
            }
            hitIndex = 0;
            res->targets[t] = cmd->targets[t];
            for (jj = 0; jj < 3; jj++) {
                s32 targetIndex = battle->formation[0][jj];

                if (targetIndex == -1) {
                    continue;
                }
                target = &battle->units[targetIndex];
                if (!(target->position & cmd->targets[t])) {
                    continue;
                }
                hit = &itemHits[hitIndex];
                hit->slot = target->slot;
                hit->hpDelta = 0;
                hit->mpDelta = 0;
                hit->mpHealed = 0;
                hit->cured = AILMENT_NONE;
                BattleUnit_ToDigimon(&target->core, &userCopy);
                if (Item_UseOnDigimon(item, &userCopy) == TRUE) {
                    effects = Item_GetEffectFlags(item);
                    if (effects & ITEM_EFFECT_MP) {
                        hit->mpDelta = Item_GetAmount(item, target->core.maxMp);
                        userCopy.mp = target->core.mp;
                    }
                    if ((effects & ITEM_EFFECT_HP) || (effects & ITEM_EFFECT_REVIVE)) {
                        hit->hpDelta = Item_GetAmount(item, target->core.maxHp);
                        userCopy.hp = target->core.hp;
                    }
                    oldAilment = target->core.ailment;
                    BattleUnit_FromDigimon(&target->core, &userCopy);
                    if (oldAilment != AILMENT_NONE && userCopy.ailment == DIGIMON_NO_AILMENT) {
                        hit->cured = oldAilment;
                    }
                    if ((effects & ITEM_EFFECT_CURE) && oldAilment == AILMENT_DEATH) {
                        hit->cured = AILMENT_DEATH;
                    }
                    hit->result = HIT_HEALED;
                } else {
                    hit->result = HIT_NO_EFFECT;
                }
                Battle_ApplyHit(&target->core, hit);
                hitIndex++;
            }
        }
        Battle_UseUpItem(battle, item);
    }
}

/* 0x0224B470 adds to the HP of a unit, between 0 and the maximum; returns the new HP. With 0 HP the unit has AILMENT_DEATH. The parts of
   an enemy made of several share the HP of the first one. */
s32 Battle_AddHp(Battle *battle, s8 unitIndex, s32 amount) {
    BattleUnit *unit = &battle->units[unitIndex];
    UnitCore *core = &unit->core;

    if (unitIndex >= BATTLE_FIRST_ENEMY && battle->isMultiEnemy == 1) {
        s32 i;
        BattleUnit *part;

        part = &battle->units[BATTLE_FIRST_ENEMY];
        for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, part++) {
            if (part->slot != -1 && part->core.species == MultiEnemy_GetFirstPart(core->species)) {
                break;
            }
        }
        core = &part->core;
    }
    core->hp += amount;
    if (core->hp <= 0) {
        core->hp = 0;
        core->ailment = AILMENT_DEATH;
    }
    if (core->maxHp < core->hp) {
        core->hp = core->maxHp;
    }
    return core->hp;
}

/* 0x0224B520 the same for the MP; a unit with 0 MP or less keeps them */
s32 Battle_AddMp(Battle *battle, s8 unitIndex, s32 amount) {
    BattleUnit *unit = &battle->units[unitIndex];
    UnitCore *core = &unit->core;

    if (unitIndex >= BATTLE_FIRST_ENEMY && battle->isMultiEnemy == 1) {
        s32 i;
        BattleUnit *part;

        part = &battle->units[BATTLE_FIRST_ENEMY];
        for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, part++) {
            if (part->slot != -1 && part->core.species == MultiEnemy_GetFirstPart(core->species)) {
                break;
            }
        }
        core = &part->core;
    }
    if (core->mp > 0) {
        core->mp += amount;
        if (core->mp < 0) {
            core->mp = 0;
        }
        if (core->maxMp < core->mp) {
            core->mp = core->maxMp;
        }
    }
    return core->mp;
}

/* 0x0224B5C8 adds the experience of every beaten enemy to Battle.expGain and returns the sum of all families. The best bonus among the own
   units counts, not the sum: experience * (100 + bonus) / 100. */
s32 Battle_ComputeExpReward(Battle *battle) {
    s32 i;
    s32 bestBonus = 0;
    BattleUnit *unit;
    s32 percent = 100;
    s32 family;
    s32 total;

    unit = battle->units;
    for (i = 0; i <= BATTLE_LAST_OWN; i++, unit++) {
        if (unit->slot != -1) {
            s16 bonus = StatBonus_GetExp(OWNER_PLAYER, unit->id);

            if (bestBonus < bonus) {
                bestBonus = bonus;
            }
        }
    }
    percent += bestBonus;
    unit = &battle->units[BATTLE_FIRST_ENEMY];
    for (i = 0; i < BATTLE_UNITS - BATTLE_FIRST_ENEMY; i++, unit++) {
        if (unit->slot != -1 && unit->core.hp <= 0) {
            EnemyData *enemy = Enemy_GetRecord(unit->core.species);

            for (family = 0; family < EXP_FAMILIES; family++) {
                battle->expGain[family] += enemy->exp[family] * percent / 100;
            }
        }
    }
    total = 0;
    for (family = 0; family < EXP_FAMILIES; family++) {
        total += battle->expGain[family];
    }
    return total;
}

/* 0x0224B6D4 money and items of the beaten enemies (gBattleEnemiesForDrops), at most three items. Species from FIRST_BOSS on have a fixed
   reward, which is given without the money bonus; then nothing else is looked at. Every other enemy gives its rare item with 9 of 210,
   otherwise one row of its drop table, by the weights out of 200. Money * (100 + best bonus) / 100. */
void Battle_ComputeDrops(Battle *battle) {
    u32 i;
    u32 j;
    u32 id;                 /* species, then number of a drop table */
    s32 own;
    s32 percent;
    s32 bestBonus;
    u32 rareItem;
    u16 sum;
    u16 fixedItem;
    s32 fixedMoney;
    DropEntry *table;
    u16 roll;
    u32 row;
    s32 bosses;
    s16 reward;
    u8 itemCount;
    BattleUnit *unit;
    u32 k;

    itemCount = 0;
    for (i = 0; i < ITEM_REWARDS; i++) {
        battle->itemRewards[i] = NO_ITEM;
    }
    bosses = 0;
    for (j = 0; j < ENEMIES_FOR_DROPS; j++) {
        id = gBattleEnemiesForDrops[j];
        if ((u16)id >= FIRST_BOSS && id != -1) {
            bosses++;
            Enemy_GetFixedReward(id, &fixedItem, &fixedMoney);
            if (fixedItem != NO_ITEM) {
                battle->itemRewards[0] = fixedItem;
            }
            battle->moneyReward += (s16)fixedMoney;
        }
    }
    if (bosses != 0) {
        return;
    }
    for (k = 0; k < ENEMIES_FOR_DROPS; k++) {
        id = Encounter_GetDropTableAt(k);
        if (id != NO_DROP_TABLE) {
            table = Encounter_GetDrops(id);
            rareItem = Encounter_GetRareDropAt(k);
            if (rareItem != NO_ITEM && BattleRand(210) >= 201) {
                battle->itemRewards[itemCount] = rareItem;
                itemCount++;
            } else {
                roll = BattleRand(200);
                sum = 0;
                for (row = 0; row < DROP_TABLE_ROWS; row++) {
                    reward = table[row].reward;
                    if (reward >= 0) {
                        if (itemCount < ITEM_REWARDS) {
                            sum += table[row].weight;
                            if (roll < sum) {
                                battle->itemRewards[itemCount] = reward;
                                itemCount++;
                                break;
                            }
                        }
                    } else {
                        sum += table[row].weight;
                        if (roll < sum) {
                            battle->moneyReward += (s16)-reward;
                            break;
                        }
                    }
                }
            }
        }
    }
    bestBonus = 0;
    percent = 100;
    unit = &battle->units[0];
    for (own = 0; own <= BATTLE_LAST_OWN; own++, unit++) {
        if (unit->slot != -1) {
            s16 bonus = StatBonus_GetMoney(OWNER_PLAYER, unit->id);

            if (bestBonus < bonus) {
                bestBonus = bonus;
            }
        }
    }
    percent += bestBonus;
    if (percent > 100) {
        battle->moneyReward = battle->moneyReward * percent / 100;
    }
}

/* 0x0224B93C percent of scan data for each enemy: 15 - (stage of the enemy - rank of the tamer) * 5 * (100 + bonus) / 100, at least 1. The
   bonus is the best TRAIT_SCAN_RATE among the own units. Only after a random encounter. */
void Battle_ComputeScanRates(Battle *battle) {
    s32 i;
    s32 j;
    s16 bonus;
    s32 bestBonus;
    BattleUnit *unit;
    DigimonData *digimon;
    s32 percent;
    s32 rank;

    for (i = 0; i < 5; i++) {
        battle->scanRate[i] = 0;
        battle->scanId[i] = 0xFFFF; /* no enemy */
    }
    if (BattleSetup_IsRandomEncounter() == 0) {
        return;
    }
    bestBonus = 0;
    percent = 100;
    unit = battle->units;
    for (i = 0; i <= BATTLE_LAST_OWN; i++, unit++) {
        if (unit->slot != -1) {
            digimon = Digimon_Find(unit->id);
            bonus = 0;
            for (j = 0; j < 4; j++) {
                if (digimon->traits[j] != -1) {
                    TraitRecord *trait = Trait_GetRecord(digimon->traits[j]);

                    if (trait->effect == TRAIT_SCAN_RATE) {
                        if (trait->stack == 0) {
                            if (bonus < trait->value) {
                                bonus = trait->value;
                            }
                        } else {
                            bonus += trait->value;
                        }
                    }
                }
            }
            if (bestBonus < bonus) {
                bestBonus = bonus;
            }
        }
    }
    percent += bestBonus;
    rank = TamerRank_Get();
    unit = &battle->units[BATTLE_FIRST_ENEMY];
    for (i = 0; i < BATTLE_UNITS - BATTLE_FIRST_ENEMY; i++, unit++) {
        if (unit->slot != -1) {
            s32 rate;

            battle->scanId[i] = unit->id;
            rate = 15 - (Species_GetStage(unit->id) - rank) * 5 * percent / 100;
            if (rate <= 0) {
                rate = 1;
            }
            battle->scanRate[i] = rate;
        }
    }
}

/* 0x0224BAC8 does the player get away? Yes if a random number of 0 to 105 is below the flee bonus + 75 when the unit is faster than the
   average of the enemies that still stand, otherwise + 50. */
BOOL Battle_TryEscape(Battle *battle, s32 unitIndex) {
    u8 count;
    u16 enemySpeed;
    s32 i;
    BattleUnit *unit;
    u16 ownSpeed;
    s32 fleeBonus;

    count = 0;
    enemySpeed = 0;
    unit = &battle->units[BATTLE_FIRST_ENEMY];
    for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
        if (unit->slot != -1 && unit->core.hp > 0) {
            count++;
            enemySpeed += unit->core.stats[STAT_SPEED][STAT_BASE] + unit->core.stats[STAT_SPEED][STAT_BUFF];
        }
    }
    enemySpeed /= count;
    unit = &battle->units[unitIndex];
    ownSpeed = unit->core.stats[STAT_SPEED][STAT_BASE] +
               unit->core.stats[STAT_SPEED][STAT_BUFF] +
               unit->core.stats[STAT_SPEED][STAT_FORMATION];
    fleeBonus = StatBonus_GetFlee(OWNER_PLAYER, unit->id);
    if (enemySpeed < ownSpeed) {
        if (BattleRand(ESCAPE_ROLL) < fleeBonus + 75) {
            return TRUE;
        }
    } else {
        if (BattleRand(ESCAPE_ROLL) < fleeBonus + 50) {
            return TRUE;
        }
    }
    return FALSE;
}

/* 0x0224BBB8 has one of the four traits this effect (TRAIT_...)? */
BOOL Battle_UnitHasTrait(Battle *battle, s32 unitIndex, s32 effect) {
    s32 i;

    for (i = 0; i < 4; i++) {
        s16 trait = battle->units[unitIndex].core.traits[i];

        if (trait != -1 && effect == Trait_GetEffect(trait)) {
            return TRUE;
        }
    }
    return FALSE;
}

/* 0x0224BC0C MP cost less TRAIT_MP_COST, at least 0 */
s16 Battle_MpCostAfterTraits(Battle *battle, s32 unitIndex, s16 cost) {
    cost = (s16)(cost - Trait_SumEffect(TRAIT_MP_COST, cost, battle->units[unitIndex].core.traits));
    if (cost < 0) {
        cost = 0;
    }
    return cost;
}

/* 0x0224BC48 turns of an ailment with the TRAIT_AILMENT_TURNS of the unit that causes it */
u8 Battle_AilmentTurnsAfterTraits(Battle *battle, s32 unitIndex, u8 turns) {
    return turns + Trait_SumEffect(TRAIT_AILMENT_TURNS, turns, battle->units[unitIndex].core.traits);
}

/* 0x0224BC78 how much of the damage the traits of the target take away: the one against the element and TRAIT_LESS_DAMAGE; 0 for earth */
s32 Battle_ElementTraitReduction(Battle *battle, s32 unitIndex, s32 element, s32 damage) {
    u8 effect;

    switch (element) {
    case ELEMENT_DARK:
        effect = TRAIT_LESS_DARK_DAMAGE;
        break;
    case ELEMENT_HOLY:
        effect = TRAIT_LESS_HOLY_DAMAGE;
        break;
    case ELEMENT_STEEL:
        effect = TRAIT_LESS_STEEL_DAMAGE;
        break;
    case ELEMENT_FIRE:
        effect = TRAIT_LESS_FIRE_DAMAGE;
        break;
    case ELEMENT_THUNDER:
        effect = TRAIT_LESS_THUNDER_DAMAGE;
        break;
    case ELEMENT_WATER:
        effect = TRAIT_LESS_WATER_DAMAGE;
        break;
    case ELEMENT_WIND:
        effect = TRAIT_LESS_WIND_DAMAGE;
        break;
    default:
        return 0;
    }
    return Trait_SumEffect(effect, damage, battle->units[unitIndex].core.traits) +
           Trait_SumEffect(TRAIT_LESS_DAMAGE, damage, battle->units[unitIndex].core.traits);
}

/* 0x0224BD28 copies a unit into a DigimonData, so that the functions for items and healing moves can work on it */
void BattleUnit_ToDigimon(UnitCore *core, DigimonData *digimon) {
    s32 i;

    digimon->hp = core->hp;
    digimon->hpMax = core->maxHp;
    digimon->mp = core->mp;
    digimon->mpMax = core->maxMp;
    digimon->stat[STAT_ATTACK] = core->stats[STAT_ATTACK][STAT_BASE] +
                                 core->stats[STAT_ATTACK][STAT_BUFF] +
                                 core->stats[STAT_ATTACK][STAT_FORMATION];
    digimon->stat[STAT_DEFENSE] = core->stats[STAT_DEFENSE][STAT_BASE] +
                                  core->stats[STAT_DEFENSE][STAT_BUFF] +
                                  core->stats[STAT_DEFENSE][STAT_FORMATION];
    digimon->stat[STAT_SPIRIT] = core->stats[STAT_SPIRIT][STAT_BASE] +
                                 core->stats[STAT_SPIRIT][STAT_BUFF] +
                                 core->stats[STAT_SPIRIT][STAT_FORMATION];
    digimon->stat[STAT_SPEED] = core->stats[STAT_SPEED][STAT_BASE] +
                                core->stats[STAT_SPEED][STAT_BUFF] +
                                core->stats[STAT_SPEED][STAT_FORMATION];
    digimon->ailment = core->ailment == AILMENT_NONE ? DIGIMON_NO_AILMENT : core->ailment;
    for (i = 0; i < 4; i++) {
        digimon->traits[i] = core->traits[i];
    }
}

/* 0x0224BDE4 takes HP, MP and ailment back from the DigimonData */
void BattleUnit_FromDigimon(UnitCore *core, DigimonData *digimon) {
    core->hp = digimon->hp;
    core->maxHp = digimon->hpMax;
    core->mp = digimon->mp;
    core->maxMp = digimon->mpMax;
    if (digimon->ailment != DIGIMON_NO_AILMENT) {
        core->ailment = digimon->ailment;
    } else {
        core->ailment = AILMENT_NONE;
        core->ailmentTurns = 0;
        core->poisonDamage = 0;
    }
}

/* 0x0224BE38 takes one item off Battle.items; when it was the last of its kind the others move up */
void Battle_UseUpItem(Battle *battle, u16 item) {
    s32 i;
    BattleItem *stack = battle->items;
    BattleItem *next;

    for (i = 0; i < BATTLE_ITEMS; i++, stack++) {
        if (stack->id == item) {
            if (--stack->count != 0) {
                return;
            }
            next = stack + 1;
            for (; i < BATTLE_ITEMS - 1; i++, stack++, next++) {
                if (next->id == NO_ITEM) {
                    break;
                }
                stack->id = next->id;
                stack->count = next->count;
            }
            for (; i < BATTLE_ITEMS; i++, stack++) {
                stack->id = NO_ITEM;
            }
            return;
        }
    }
}

/* 0x0224BED8 carries a hit out on a unit: HP, MP, ailment, buff. A unit whose HP would go below 0 gets AILMENT_DEATH and loses 5
   friendship, the latter once in a battle (CORE_FELL_ONCE); a hit that leaves exactly 0 HP does neither here. An enemy made of several
   parts takes everything with the first part, a buff with all. A stun adds one turnWait to the turnCounter. If counterattacks have
   already taken all HP of the attacker, the hit takes no HP.
   Bugs of the original: BUFF_RESIST_EARTH_... changes no stat. BUFF_RESIST_ALL_... changes only dark, fire, earth and wind, though the
   texts of its moves say all resistances; holy, steel, water and thunder stay as they are (seen in the running game). And since the
   loop over the parts uses the same j, it ends there. */
void Battle_ApplyHit(UnitCore *core, BattleHit *hit) {
    s32 count;
    Battle *battle;
    s32 firstPart;
    s32 i;
    s32 j;
    MoveData *moveData;

    if (MultiEnemy_CountParts(core->species) >= 2) {
        battle = Battle_Get();
        firstPart = MultiEnemy_GetFirstPart(core->species);
        for (i = BATTLE_FIRST_ENEMY; i < BATTLE_UNITS; i++) {
            if (firstPart == battle->units[i].core.species) {
                core = &battle->units[i].core;
                count = MULTI_ENEMY_PARTS;
                break;
            }
        }
    } else {
        count = 1;
    }
    if (gBattleHitState[HIT_STATE_IS_ATTACK] != 0 && gBattleHitState[HIT_STATE_HITS] == 0 &&
        gBattleHitState[HIT_STATE_ATTACKER_HP] <= 0) {
        hit->hpDelta = 0;
    }
    core->hp += hit->hpDelta;
    if (core->hp < 0) {
        core->hp = 0;
        core->ailment = AILMENT_DEATH;
        core->ailmentTurns = 0;
        core->poisonDamage = 0;
        if (!(core->flags & CORE_FELL_ONCE)) {
            if (core->friendship >= 5) {
                core->friendship -= 5;
            } else {
                core->friendship = 0;
            }
            core->flags |= CORE_FELL_ONCE;
        }
    } else if (core->maxHp < core->hp) {
        core->hp = core->maxHp;
    }
    if (core->maxMp > 0) {
        if (hit->mpHealed != 0) {
            core->mp += hit->mpHealed;
        } else {
            core->mp += hit->mpDelta;
        }
        if (core->mp < 0) {
            core->mp = 0;
        } else if (core->maxMp < core->mp) {
            core->mp = core->maxMp;
        }
        for (i = 0; i < UNIT_MOVES; i++) {
            if (core->moves[i].id != -1) {
                moveData = Move_GetRecord(core->moves[i].id);
                if (moveData->mpCost <= core->mp) {
                    core->moves[i].noMp = 0;
                } else {
                    core->moves[i].noMp = 1;
                }
            }
        }
    }
    if (hit->cured != AILMENT_NONE) {
        core->ailment = AILMENT_NONE;
        core->ailmentTurns = 0;
        core->poisonDamage = 0;
    }
    if (hit->ailment != AILMENT_NONE && core->ailment != hit->ailment) {
        core->ailment = hit->ailment;
        core->ailmentTurns = hit->ailmentTurns;
        if (hit->ailment == AILMENT_POISON) {
            core->poisonDamage = hit->poisonDamage;
        } else if (hit->ailment == AILMENT_STUN) {
            core->turnCounter += core->turnWait;
        }
    }
    for (j = 0; j < count; j++) {
        if (count == MULTI_ENEMY_PARTS) {
            if (battle->units[BATTLE_FIRST_ENEMY + j].slot == -1) {
                continue;
            }
            core = &battle->units[BATTLE_FIRST_ENEMY + j].core;
        }
        if (hit->buff == BUFF_NONE) {
            continue;
        }
        switch (hit->buff) {
        case BUFF_ATTACK_UP:
        case BUFF_ATTACK_DOWN:
            core->stats[STAT_ATTACK][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_DEFENSE_UP:
        case BUFF_DEFENSE_DOWN:
            core->stats[STAT_DEFENSE][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_SPIRIT_UP:
        case BUFF_SPIRIT_DOWN:
            core->stats[STAT_SPIRIT][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_SPEED_UP:
        case BUFF_SPEED_DOWN:
            core->stats[STAT_SPEED][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_RESIST_DARK_UP:
        case BUFF_RESIST_DARK_DOWN:
            core->stats[STAT_RESIST + ELEMENT_DARK][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_RESIST_HOLY_UP:
        case BUFF_RESIST_HOLY_DOWN:
            core->stats[STAT_RESIST + ELEMENT_HOLY][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_RESIST_STEEL_UP:
        case BUFF_RESIST_STEEL_DOWN:
            core->stats[STAT_RESIST + ELEMENT_STEEL][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_RESIST_FIRE_UP:
        case BUFF_RESIST_FIRE_DOWN:
            core->stats[STAT_RESIST + ELEMENT_FIRE][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_RESIST_THUNDER_UP:
        case BUFF_RESIST_THUNDER_DOWN:
            core->stats[STAT_RESIST + ELEMENT_THUNDER][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_RESIST_WATER_UP:
        case BUFF_RESIST_WATER_DOWN:
            core->stats[STAT_RESIST + ELEMENT_WATER][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_RESIST_WIND_UP:
        case BUFF_RESIST_WIND_DOWN:
            core->stats[STAT_RESIST + ELEMENT_WIND][STAT_BUFF] = hit->buffValue;
            break;
        case BUFF_RESIST_ALL_UP:
        case BUFF_RESIST_ALL_DOWN:
            for (j = STAT_RESIST + ELEMENT_DARK; j <= STAT_RESIST + ELEMENT_WIND; j++) {
                core->stats[j][STAT_BUFF] = hit->buffValue;
            }
            break;
        }
        core->buff = hit->buff;
        core->buffTurns = hit->buffTurns;
        core->buffValue = hit->buffValue;
    }
    gBattleHitState[HIT_STATE_ATTACKER_HP] -= gBattleHitState[HIT_STATE_COUNTER];
    gBattleHitState[HIT_STATE_HITS]++;
}
