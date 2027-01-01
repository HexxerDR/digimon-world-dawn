/* Overlay 2, file 0224C298: enemy AI, which command an enemy gives and to whom. 9 functions 0x0224C298-0x0224D8F8. No own data.
 * Masks of columns: 0x10 = the first column ... 1 = the last one (BattleUnit.position). The range of a move is such a mask too, and it can
 * be pushed along the columns unless the move is fixed. The loops that push it are written as for with a break at the start: the ROM
 * tests at the top, a while loop gives other bytes. */
#include "types.h"
#include "shared/battle.h"
#include "shared/battle_work.h"
#include "shared/loading.h"
#include "shared/save.h"
#include "shared/save_data.h"

enum {
    HEALING_SLOT = 4,       /* EnemyData.moves[4]: a healing move, if there is one */
    AI_MOVE_SLOTS = 4,      /* the moves before it, which are drawn by their weights */
    AI_FRONT = 3,           /* places of a formation that fight */
    AI_PICKS = 5,           /* BattleCmd.targets */
    NO_STAT = 0xFF,

    /* the ranges of three columns around the second, third and fourth column */
    RANGE_FIRST_THREE = 0x1C,
    RANGE_MIDDLE_THREE = 0xE,
    RANGE_LAST_THREE = 7
};

/* whom a status move against defense or with poison shall hit */
enum {
    WISH_ANYBODY = 0,
    WISH_HIGH_LEVEL = 1,
    WISH_FEW_HP = 2
};

/* Views of the move record and of the enemy record that only this file uses */
typedef struct MoveKindView {
    u8 pad0[5];
    u8 kind;   /* 0x05: MOVE_ATTACK ... */
} MoveKindView;
typedef struct EnemyMoveView {
    u8 pad0[0x2E];
    u16 moves[4];   /* 0x2E */
    u8 pad36[2];
    u8 moveWeights[4];   /* 0x38: 1 to 100, other values = never */
} EnemyMoveView;
typedef union MoveUseWord {
    struct {
        u32 scope : 16;
        u32 count : 8;      /* how many times the user picks targets */
        u32 range : 7;
        u32 fixed : 1;
    } f;
    u8 bytes[4];
} MoveUseWord;
typedef struct MoveUseView {
    u8 pad0[0x10];
    MoveUseWord use;
} MoveUseView;

BOOL AI_RollCheck(s32 min1, s32 sides1, s32 min2, s32 sides2);
u8 AI_PickTargetByRoll(Battle *battle, s32 count, s8 *candidates);
s32 AI_FindHealingSlot(EnemyData *enemy);
s32 AI_TryHealing(Battle *battle, s8 unitIndex, u16 move);
BOOL AI_TryFlee(Battle *battle, s32 unitIndex);
s32 AI_PickMoveSlot(Battle *battle, s32 unitIndex);
void AI_TargetAttack(Battle *battle, s8 unitIndex, u16 move);
void AI_TargetStatusMove(Battle *battle, s8 unitIndex, u16 move);

static inline BOOL AI_IsFainted(const BattleUnit *unit)
{
    return unit->core.hp <= 0;
}

/* writes the command: the same targets for each of the picks the move has */
static inline void AI_SetCommand(BattleCmd *cmd, s32 unitIndex, u16 move, MoveUseView *moveData, u8 targets)
{
    s32 k;

    cmd->unit = unitIndex;
    cmd->move = move;
    for (k = 0; k < AI_PICKS; k++) {
        if (k < moveData->use.f.count) {
            cmd->targets[k] = targets;
        } else {
            cmd->targets[k] = 0;
        }
    }
}

/* 0x0224C298 fills Battle.cmd for an enemy. In this order: a boss changes itself; it heals; it flees; it draws one of its first four
   moves */
void AI_ChooseAction(Battle *battle, s8 unitIndex) {
    BattleUnit *unit = &battle->units[unitIndex];
    EnemyData *enemy = Enemy_GetRecord(unit->id);
    s32 slot;

    if (Battle_GetBossChange(battle, MultiEnemy_GetFirstPart(unit->id), 1)) {
        BattleCmd *cmd = &battle->cmd;

        cmd->unit = unitIndex;
        cmd->move = COMMAND_BOSS_CHANGE;
        return;
    }
    slot = AI_FindHealingSlot(enemy);
    if (slot > 0 && AI_TryHealing(battle, unitIndex, enemy->moves[slot]) == 1) {
        return;
    }
    if (enemy->canFlee == 1 && AI_TryFlee(battle, unitIndex) == 1) {
        return;
    }
    slot = AI_PickMoveSlot(battle, unitIndex);
    switch (((MoveKindView *)Move_GetRecord(enemy->moves[slot]))->kind) {
    case MOVE_ATTACK:
        AI_TargetAttack(battle, unitIndex, enemy->moves[slot]);
        break;
    case MOVE_STATUS:
        AI_TargetStatusMove(battle, unitIndex, enemy->moves[slot]);
        break;
    case MOVE_SUPPORT:
        break;
    }
}

/* 0x0224C3B4 throws two dice of 1 to sides: TRUE if both show at least their minimum */
BOOL AI_RollCheck(s32 min1, s32 sides1, s32 min2, s32 sides2) {
    if (Random_Below(sides1) + 1 < min1) {
        return FALSE;
    }
    return Random_Below(sides2) + 1 >= min2;
}

/* 0x0224C3F8 picks one of one to three units, each about as often; returns its position mask */
u8 AI_PickTargetByRoll(Battle *battle, s32 count, s8 *candidates) {
    BattleUnit *unit;
    u16 roll = Random_Below(98) + 1;

    if (count == 1) {
        unit = &battle->units[candidates[0]];
    } else if (count == 2) {
        if (roll <= 50) {
            unit = &battle->units[candidates[0]];
        } else {
            unit = &battle->units[candidates[1]];
        }
    } else {
        roll = Random_Below(98) + 1;
        if (roll <= 33) {
            unit = &battle->units[candidates[0]];
        } else if (roll <= 66) {
            unit = &battle->units[candidates[1]];
        } else {
            unit = &battle->units[candidates[2]];
        }
    }
    return unit->position;
}

/* 0x0224C4EC HEALING_SLOT if the enemy has a support move there, else -1. The test against -1 can never fail, but the ROM has it. */
s32 AI_FindHealingSlot(EnemyData *enemy) {
    if (enemy->moves[HEALING_SLOT] != NO_MOVE && enemy->moves[HEALING_SLOT] != -1 &&
        Move_GetKind(enemy->moves[HEALING_SLOT]) == MOVE_SUPPORT) {
        return HEALING_SLOT;
    }
    return -1;
}

/* 0x0224C524 heals if an enemy has a third of its HP or less: the one with the fewest HP and those the range of the move reaches as well.
   Not each time: both dice of AI_RollCheck must show 150 of 220 or more. Returns 1 if the command is written. */
s32 AI_TryHealing(Battle *battle, s8 unitIndex, u16 move)
{
    s32 weakest = -1;
    s32 i;
    BattleUnit *unit;
    s32 minHp = MAX_HP_MP;
    u8 bestRange;
    u8 range;
    u8 position;
    u8 count;               /* columns of the range, later the length of ranges */
    u8 steps;
    s32 j;
    s32 total;
    u8 ranges[4];
    BattleCmd *cmd;

    for (unit = &battle->units[BATTLE_FIRST_ENEMY], i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
        if (unit->slot == -1) {
            continue;
        }
        if (unit->core.hp > 0 && unit->core.hp <= unit->core.maxHp / 3 && unit->core.hp < minHp) {
            weakest = (s8)i;
            minHp = unit->core.hp;
        }
    }
    if (weakest == -1) {
        return 0;
    }
    if (AI_RollCheck(150, 220, 150, 220) == TRUE) {
        position = battle->units[weakest].position;
        range = ((MoveTargeting *)Move_GetRecord(move))->t.w.range & POSITION_ALL;
        count = 0;
        for (i = 0; i < BATTLE_COLUMNS; i++) {
            if (range & (POSITION_FIRST >> i)) {
                count++;
            }
        }
        if (count == 1) {
            range = position;
        } else if (count != BATTLE_COLUMNS) {
            if (position & POSITION_FIRST) {
                for (i = 0; i < BATTLE_COLUMNS; i++) {
                    if (range & POSITION_FIRST) {
                        break;
                    }
                    range <<= 1;
                }
            } else if (position & POSITION_LAST) {
                for (i = 0; i < BATTLE_COLUMNS; i++) {
                    if (range & POSITION_LAST) {
                        break;
                    }
                    range >>= 1;
                }
            } else {
                for (;;) {
                    if (range & POSITION_FIRST) {
                        break;
                    }
                    range <<= 1;
                }
                if (Random_Below(219) + 1 <= 177) {
                    steps = BATTLE_COLUMNS + 1 - count;
                    for (i = 0; i < steps; i++) {
                        if (range & position) {
                            total = 0;
                            unit = &battle->units[BATTLE_FIRST_ENEMY];
                            for (j = BATTLE_FIRST_ENEMY; j <= BATTLE_LAST_ENEMY; unit++, j++) {
                                if (unit->slot == -1 || AI_IsFainted(unit)) {
                                    continue;
                                }
                                if (unit->position & range) {
                                    total += unit->core.hp;
                                }
                            }
                            /* Mistake of the original: the lowest total is never kept, so the last range with a target wins */
                            if (total > 0 && total < 50000) {
                                bestRange = range;
                            }
                        }
                        range >>= 1;
                    }
                    range = bestRange;
                } else {
                    steps = BATTLE_COLUMNS + 1 - count;
                    count = 0;
                    for (i = 0; i < steps; i++) {
                        if (range & position) {
                            ranges[count] = range;
                            count++;
                        }
                        range >>= 1;
                    }
                    range = ranges[Random_Below(count)];
                }
            }
        }
        cmd = &battle->cmd;
        cmd->unit = unitIndex;
        cmd->move = move;
        cmd->targets[0] = range | TARGET_OWN_SIDE;
        cmd->targets[1] = cmd->targets[2] = cmd->targets[3] = cmd->targets[4] = 0;
        return 1;
    }
    return 0;
}

/* 0x0224C7E0 with half of its HP or less the enemy flees in fleeChance percent of the cases */
BOOL AI_TryFlee(Battle *battle, s32 unitIndex) {
    BattleUnit *unit = &battle->units[unitIndex];

    if (unit->core.hp <= unit->core.maxHp / 2) {
        EnemyData *enemy = Enemy_GetRecord(unit->id);

        if (Random_Below(100) < enemy->fleeChance) {
            BattleCmd *cmd = &battle->cmd;

            cmd->unit = unitIndex;
            cmd->move = COMMAND_FLEE;
            return TRUE;
        }
    }
    return FALSE;
}

/* 0x0224C85C draws one of the first four moves by their weights; -1 = none. A fixed move only counts if somebody stands in its range. */
s32 AI_PickMoveSlot(Battle *battle, s32 unitIndex) {
    u16 passed;             /* sum of the weights so far */
    s8 slots[4];
    s8 i;
    u16 sum;
    EnemyMoveView *enemy;
    s8 *slotPtr;
    s8 k;
    s8 slot;
    u16 roll;
    s8 j;
    u16 move;
    MoveTargeting *moveData;
    BOOL isUsable;
    u32 range;
    BattleUnit *unit;
    s32 count;

    enemy = Enemy_GetRecord(battle->units[unitIndex].id);
    sum = 0;
    count = 0;
    for (i = 0; i < AI_MOVE_SLOTS; i++) {
        move = enemy->moves[i];
        /* the test against -1 can never fail, but the ROM has it */
        if (move != NO_MOVE && move != -1 && enemy->moveWeights[i] >= 1 && enemy->moveWeights[i] <= 100) {
            moveData = Move_GetRecord(move);
            isUsable = FALSE;
            range = (u8)(moveData->t.w.range & POSITION_ALL);
            if (moveData->t.b.fixed == 1) {
                if (moveData->t.b.ownSide == 0) {
                    for (k = 0; k < AI_FRONT; k++) {
                        s32 other = battle->formation[0][k];

                        if (other != -1) {
                            unit = &battle->units[other];
                            if (unit->core.hp > 0 && (unit->position & range) != 0) {
                                isUsable = TRUE;
                                break;
                            }
                        }
                    }
                } else {
                    for (k = 0; k < 6; k++) {
                        s32 other = battle->formation[1][k];

                        if (other != -1) {
                            unit = &battle->units[other];
                            if (unit->core.hp > 0 && (unit->position & range) != 0) {
                                isUsable = TRUE;
                                break;
                            }
                        }
                    }
                }
            } else {
                isUsable = TRUE;
            }
            if (isUsable == TRUE) {
                slots[count] = i;
                count = (count + 1) & 0xFF;     /* as u8 it lands in another register */
                sum += enemy->moveWeights[i];
            }
        }
    }
    roll = Random_Below(sum);
    passed = 0;
    j = 0;
    /* a counting for gives other bytes: the ROM takes the start of slots only behind this test */
    if (count > 0) {
        slotPtr = slots;
        do {
            slot = *slotPtr;
            passed += enemy->moveWeights[slot];
            if (roll < passed) {
                return slot;
            }
            slotPtr++;
            j++;
        } while (j < count);
    }
    return -1;
}

/* 0x0224CA48 targets of an attack. A fixed move or one for all columns: its own range. A move for several columns: the range that reaches
   most units, at least two (with several such ranges the one with the highest sum of levels), if both dice of AI_RollCheck show 110 of
   220 or more. Otherwise a unit by chance, with the range pushed to it. The units with the highest level and with the fewest HP are
   looked for too, but AI_PickTargetByRoll overwrites that: the original does not use it. */
void AI_TargetAttack(Battle *battle, s8 unitIndex, u16 move)
{
    u8 targets;
    BattleCmd *cmd;
    MoveUseView *moveData;
    u8 range;
    u8 rangeSize;
    u8 hitCount;
    u8 best;
    u8 count;            /* of candidates; later of the units with the fewest HP */
    u8 tieCount;
    u8 position;
    s32 minHp;
    s32 m;
    u8 levelCount;
    u8 aliveCount;
    s32 j;
    u16 levelSum;
    u16 bestLevel;       /* highest level so far: summed per target range, then per single unit */
    s32 i;
    s32 k;
    s8 alive[4];
    u8 candidates[4];
    u8 ties[4];

    cmd = &battle->cmd;
    moveData = Move_GetRecord(move);
    range = moveData->use.bytes[3] & POSITION_ALL;

    rangeSize = 0;
    for (k = 0; k < BATTLE_COLUMNS; k++) {
        if (range & (POSITION_FIRST >> k)) {
            rangeSize++;
        }
    }

    if (rangeSize == BATTLE_COLUMNS || moveData->use.f.fixed == 1) {
        AI_SetCommand(cmd, unitIndex, move, moveData, range);
        return;
    }

    if (rangeSize > 1) {
        for (;;) {
            if (range & POSITION_FIRST) {
                break;
            }
            range <<= 1;
        }
        best = 0;
        for (;;) {
            hitCount = 0;
            for (k = 0; k < AI_FRONT; k++) {
                s8 other = battle->formationList[k];
                BattleUnit *unit;

                if (other == -1) {
                    continue;
                }
                unit = &battle->units[other];
                if (unit->core.hp <= 0) {
                    continue;
                }
                if (range & unit->position) {
                    hitCount++;
                }
            }
            if (best < hitCount) {
                best = hitCount;
                count = 1;
                candidates[0] = range;
            } else if (best != 0 && best == hitCount) {
                candidates[count] = range;
                count++;
            }
            if (range & POSITION_LAST) {
                break;
            }
            range >>= 1;
        }

        if (best > 1) {
            if (count > 1) {
                tieCount = 0;
                bestLevel = 0;
                for (i = 0; i < count; i++) {
                    levelSum = 0;
                    for (j = 0; j < AI_FRONT; j++) {
                        s8 other = battle->formationList[j];
                        BattleUnit *unit;

                        if (other == -1) {
                            continue;
                        }
                        unit = &battle->units[other];
                        if (unit->core.hp <= 0) {
                            continue;
                        }
                        if (candidates[i] & unit->position) {
                            levelSum += unit->core.level;
                        }
                    }
                    if (bestLevel < levelSum) {
                        bestLevel = levelSum;
                        tieCount = 1;
                        ties[0] = candidates[i];
                    } else if (bestLevel == levelSum) {
                        ties[tieCount] = candidates[i];
                        tieCount++;
                    }
                }
                if (tieCount > 1) {
                    targets = ties[Random_Below(tieCount)];
                } else {
                    targets = ties[0];
                }
            } else {
                targets = candidates[0];
            }
            if (AI_RollCheck(110, 220, 110, 220) == TRUE) {
                AI_SetCommand(cmd, unitIndex, move, moveData, targets);
                return;
            }
        }
    }

    for (k = 0; k < AI_FRONT; k++) {
        alive[k] = -1;
        candidates[k] = ties[k] = 0;
    }

    count = 0;
    levelCount = 0;
    aliveCount = 0;
    bestLevel = 0;
    minHp = MAX_HP_MP;
    for (m = 0; m < AI_FRONT; m++) {
        s8 other = battle->formationList[m];
        BattleUnit *unit;

        if (other == -1) {
            continue;
        }
        unit = &battle->units[other];
        if (unit->core.hp <= 0) {
            continue;
        }
        if (bestLevel < unit->core.level) {
            bestLevel = unit->core.level;
            levelCount = 1;
            candidates[0] = unit->position;
        } else if (bestLevel == unit->core.level) {
            candidates[levelCount] = unit->position;
            levelCount++;
        }
        if (unit->core.hp < minHp) {
            minHp = unit->core.hp;
            count = 1;
            ties[0] = unit->position;
        } else if (minHp == unit->core.hp) {
            ties[count] = unit->position;
            count++;
        }
        alive[aliveCount] = other;
        aliveCount++;
    }

    candidates[0] = AI_PickTargetByRoll(battle, aliveCount, alive);

    if (rangeSize > 1) {
        targets = moveData->use.bytes[3] & POSITION_ALL;
        position = candidates[0];
        if (position & POSITION_FIRST) {
            for (;;) {
                if (targets & POSITION_FIRST) {
                    break;
                }
                targets <<= 1;
            }
        } else if (position & POSITION_LAST) {
            for (;;) {
                if (targets & POSITION_LAST) {
                    break;
                }
                targets >>= 1;
            }
        } else if (rangeSize == 2) {
            if (Random_Below(100) & 1) {
                for (;;) {
                    if (targets & POSITION_FIRST) {
                        break;
                    }
                    targets <<= 1;
                }
                position = candidates[0];
                for (;;) {
                    if (position & targets) {
                        break;
                    }
                    if (targets & POSITION_LAST) {
                        break;
                    }
                    targets >>= 1;
                }
            } else {
                for (;;) {
                    if (targets & POSITION_LAST) {
                        break;
                    }
                    targets >>= 1;
                }
                position = candidates[0];
                for (;;) {
                    if (position & targets) {
                        break;
                    }
                    if (targets & POSITION_FIRST) {
                        break;
                    }
                    targets <<= 1;
                }
            }
        } else if (rangeSize == 3) {
            if (position & (POSITION_FIRST >> 1)) {
                targets = RANGE_FIRST_THREE;
            } else if (position & (POSITION_FIRST >> 2)) {
                targets = RANGE_MIDDLE_THREE;
            } else if (position & (POSITION_FIRST >> 3)) {
                targets = RANGE_LAST_THREE;
            }
        } else if ((Random_Below(100) & 1) && !(targets & POSITION_LAST)) {
            targets >>= 1;
        }
    } else {
        targets = candidates[0];
    }
    AI_SetCommand(cmd, unitIndex, move, moveData, targets);
}

/* 0x0224CFB0 targets of a status move. A fixed move or one for all columns: its own range (scope 1 = the column of the user). A move for
   several columns: the range that reaches most units, at least two. Otherwise one unit, with the range pushed to it:
     against the player: a move against attack, speed or spirit goes to the unit with the highest value; one against defense or with
       poison to the highest level, the fewest HP or any; every other move to one with a high level.
     own side: a move for attack, speed, spirit or defense goes to the unit with the lowest value, a counter to the one with the most HP.
   "Highest level" and "fewest HP" are lists that also keep the units which held the record on the way, so earlier ones can be drawn. */
void AI_TargetStatusMove(Battle *battle, s8 unitIndex, u16 move) {
    u8 k;                   /* length of a list; at the end the targets */
    BattleCmd *cmd;
    MoveTargeting *moveData;
    u8 best;                /* most units in a range; later the length of a list */
    u8 rangeSize;
    u8 range;
    s32 i;
    u8 targets;
    u8 hitCount;            /* units in the range; later the length of alive */
    BattleUnit *unit;
    u16 bestStat;
    s8 alive[6];
    u8 candidates[5];
    u8 ties[5];

    cmd = &battle->cmd;
    moveData = (MoveTargeting *)Move_GetRecord(move);
    rangeSize = 0;
    range = moveData->t.w.range & POSITION_ALL;
    for (i = 0; i < BATTLE_COLUMNS; i++) {
        if (range & (POSITION_FIRST >> i)) {
            rangeSize++;
        }
    }
    if (rangeSize == BATTLE_COLUMNS || moveData->t.b.fixed == 1) {
        if (moveData->t.w.scope == 1) {
            range = battle->units[unitIndex].position;
        }
        cmd->unit = unitIndex;
        cmd->move = move;
        for (i = 0; i < AI_PICKS; i++) {
            if (i < moveData->t.b.count) {
                cmd->targets[i] = range;
                if (moveData->t.b.ownSide == 1) {
                    cmd->targets[i] |= TARGET_OWN_SIDE;
                }
            } else {
                cmd->targets[i] = 0;
            }
        }
        return;
    }
    if (moveData->t.b.ownSide == 0) {
        if (rangeSize > 1) {
            for (;;) {
                if (range & POSITION_FIRST) {
                    break;
                }
                range <<= 1;
            }
            best = 0;
            for (;;) {
                hitCount = 0;
                for (i = 0; i < AI_FRONT; i++) {
                    s32 other = battle->formation[0][i];

                    if (other != -1) {
                        unit = &battle->units[other];
                        if (unit->core.hp > 0 && (range & unit->position)) {
                            hitCount++;
                        }
                    }
                }
                if (best < hitCount) {
                    best = hitCount;
                    k = 1;
                    candidates[0] = range;
                } else if (best != 0 && best == hitCount) {
                    candidates[k] = range;
                    k++;
                }
                if (range & POSITION_LAST) {
                    break;
                }
                range >>= 1;
            }
            if (best > 1) {
                if (k <= 1) {
                    targets = candidates[0];
                } else {
                    targets = candidates[Random_Below(k)];
                }
                cmd->unit = unitIndex;
                cmd->move = move;
                for (i = 0; i < AI_PICKS; i++) {
                    if (i < moveData->t.b.count) {
                        cmd->targets[i] = targets;
                    } else {
                        cmd->targets[i] = 0;
                    }
                }
                return;
            }
        }
        {
            u8 type = moveData->effects[0].type;
            u8 stat = NO_STAT;

            if (type == MOVE_EFFECT_ATTACK) {
                stat = STAT_ATTACK;
            } else if (type == MOVE_EFFECT_SPEED) {
                stat = STAT_SPEED;
            } else if (type == MOVE_EFFECT_SPIRIT) {
                stat = STAT_SPIRIT;
            }
            if (stat != NO_STAT) {
                u8 tieCount = 0;

                bestStat = 0;
                for (i = 0; i < AI_FRONT; i++) {
                    s32 other = battle->formation[0][i];

                    if (other != -1) {
                        UnitCore *core;

                        unit = &battle->units[other];
                        core = &unit->core;
                        if (core->hp > 0) {
                            u16 value = core->stats[stat][STAT_BASE] + core->stats[stat][STAT_BUFF];

                            if (bestStat < value) {
                                bestStat = value;
                                tieCount = 1;
                                ties[0] = unit->position;
                            } else if (bestStat == value) {
                                ties[tieCount] = unit->position;
                                tieCount++;
                            }
                        }
                    }
                }
                if (tieCount <= 1) {
                    candidates[0] = ties[0];
                } else {
                    candidates[0] = ties[Random_Below(tieCount)];
                }
            } else {
                s32 maxLevel;
                s32 minHp;
                s32 j;

                for (i = 0; i < AI_FRONT; i++) {
                    alive[i] = -1;
                    candidates[i] = ties[i] = 0;
                }
                k = 0;
                best = 0;
                hitCount = 0;
                maxLevel = 0;
                minHp = MAX_HP_MP;
                for (j = 0; j < AI_FRONT; j++) {
                    s8 other = battle->formation[0][j];

                    if (other != -1) {
                        unit = &battle->units[other];
                        if (unit->core.hp > 0) {
                            if (maxLevel <= unit->core.level) {
                                maxLevel = unit->core.level;
                                candidates[best] = unit->position;
                                best++;
                            }
                            if (unit->core.hp <= minHp) {
                                minHp = unit->core.hp;
                                ties[k] = unit->position;
                                k++;
                            }
                            alive[hitCount] = other;
                            hitCount++;
                        }
                    }
                }
                if (moveData->effects[0].type == MOVE_EFFECT_DEFENSE || moveData->effects[0].type == MOVE_EFFECT_POISON) {
                    s32 wish = WISH_ANYBODY;

                    if (Random_Below(124) + 1 <= 80) {
                        wish = WISH_HIGH_LEVEL;
                    }
                    if (wish == WISH_ANYBODY && Random_Below(124) + 1 <= 65) {
                        wish = WISH_FEW_HP;
                    }
                    if (wish == WISH_ANYBODY && Random_Below(124) + 1 <= 80) {
                        wish = WISH_HIGH_LEVEL;
                    }
                    if (wish == WISH_ANYBODY && Random_Below(124) + 1 <= 65) {
                        wish = WISH_FEW_HP;
                    }
                    if (wish == WISH_ANYBODY) {
                        candidates[0] = AI_PickTargetByRoll(battle, hitCount, alive);
                    } else if (wish == WISH_HIGH_LEVEL) {
                        candidates[0] = candidates[Random_Below(best)];
                    } else if (wish == WISH_FEW_HP) {
                        candidates[0] = ties[Random_Below(k)];
                    }
                } else {
                    candidates[0] = candidates[Random_Below(best)];
                }
            }
        }
    } else {
        if (rangeSize > 1) {
            for (;;) {
                if (range & POSITION_FIRST) {
                    break;
                }
                range <<= 1;
            }
            best = 0;
            for (;;) {
                hitCount = 0;
                unit = &battle->units[BATTLE_FIRST_ENEMY];
                for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; unit++, i++) {
                    if (unit->slot != -1 && unit->core.hp > 0 && (range & unit->position)) {
                        hitCount++;
                    }
                }
                if (best < hitCount) {
                    best = hitCount;
                    k = 1;
                    candidates[0] = range;
                } else if (best != 0 && best == hitCount) {
                    candidates[k] = range;
                    k++;
                }
                if (range & POSITION_LAST) {
                    break;
                }
                range >>= 1;
            }
            if (best > 1) {
                if (k <= 1) {
                    targets = candidates[0];
                } else {
                    targets = candidates[Random_Below(k)];
                }
                cmd->unit = unitIndex;
                cmd->move = move;
                for (i = 0; i < AI_PICKS; i++) {
                    if (i < moveData->t.b.count) {
                        cmd->targets[i] = targets | TARGET_OWN_SIDE;
                    } else {
                        cmd->targets[i] = 0;
                    }
                }
                return;
            }
        }
        {
            u8 type = moveData->effects[0].type;
            u8 stat = NO_STAT;

            if (type == MOVE_EFFECT_ATTACK) {
                stat = STAT_ATTACK;
            } else if (type == MOVE_EFFECT_SPEED) {
                stat = STAT_SPEED;
            } else if (type == MOVE_EFFECT_SPIRIT) {
                stat = STAT_SPIRIT;
            } else if (type == MOVE_EFFECT_DEFENSE) {
                stat = STAT_DEFENSE;
            }
            if (stat != NO_STAT) {
                bestStat = 9999;
                best = 0;
                unit = &battle->units[BATTLE_FIRST_ENEMY];
                for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
                    if (unit->slot != -1) {
                        UnitCore *core = &unit->core;

                        if (core->hp > 0) {
                            u16 value = core->stats[stat][STAT_BASE] + core->stats[stat][STAT_BUFF];

                            if (bestStat > value) {
                                bestStat = value;
                                ties[0] = unit->position;
                                best = 1;
                            } else if (value == bestStat) {
                                ties[best] = unit->position;
                                best++;
                            }
                        }
                    }
                }
            } else if (type == MOVE_EFFECT_COUNTER) {
                best = 0;
                bestStat = 0;
                unit = &battle->units[BATTLE_FIRST_ENEMY];
                for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
                    if (unit->slot != -1) {
                        s32 hp = unit->core.hp;

                        if (hp > 0) {
                            if (bestStat < hp) {
                                bestStat = hp;
                                best = 1;
                                ties[0] = unit->position;
                            } else if (bestStat == hp) {
                                ties[best] = unit->position;
                                best++;
                            }
                        }
                    }
                }
            }
            if (best <= 1) {
                candidates[0] = ties[0];
            } else {
                candidates[0] = ties[Random_Below(best)];
            }
        }
    }
    if (rangeSize > 1) {
        u8 position;

        k = moveData->t.w.range & POSITION_ALL;
        if (candidates[0] & POSITION_FIRST) {
            for (;;) {
                if (k & POSITION_FIRST) {
                    break;
                }
                k <<= 1;
            }
        } else if (candidates[0] & POSITION_LAST) {
            for (;;) {
                if (k & POSITION_LAST) {
                    break;
                }
                k >>= 1;
            }
        } else if (rangeSize == 2) {
            if (Random_Below(100) & 1) {
                for (;;) {
                    if (k & POSITION_FIRST) {
                        break;
                    }
                    k <<= 1;
                }
                position = candidates[0];
                for (;;) {
                    if (position & k) {
                        break;
                    }
                    if (k & POSITION_LAST) {
                        break;
                    }
                    k >>= 1;
                }
            } else {
                for (;;) {
                    if (k & POSITION_LAST) {
                        break;
                    }
                    k >>= 1;
                }
                position = candidates[0];
                for (;;) {
                    if (position & k) {
                        break;
                    }
                    if (k & POSITION_FIRST) {
                        break;
                    }
                    k <<= 1;
                }
            }
        } else if (rangeSize == 3) {
            if (candidates[0] & (POSITION_FIRST >> 1)) {
                k = RANGE_FIRST_THREE;
            } else if (candidates[0] & (POSITION_FIRST >> 2)) {
                k = RANGE_MIDDLE_THREE;
            } else if (candidates[0] & (POSITION_FIRST >> 3)) {
                k = RANGE_LAST_THREE;
            }
        } else if ((Random_Below(100) & 1) && !(k & POSITION_LAST)) {
            k >>= 1;
        }
    } else {
        k = candidates[0];
    }
    cmd->unit = unitIndex;
    cmd->move = move;
    for (i = 0; i < AI_PICKS; i++) {
        if (i < moveData->t.b.count) {
            cmd->targets[i] = k;
            if (moveData->t.b.ownSide == 1) {
                cmd->targets[i] |= TARGET_OWN_SIDE;
            }
        } else {
            cmd->targets[i] = 0;
        }
    }
}
