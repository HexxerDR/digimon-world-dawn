/* Overlay 2, file 0224C298: enemy AI, made from src\ov02\func_<ADDR>.c: 9 functions
 * 0x0224C298-0x0224D8F8. No own data. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov02.h"
#include "shared/arm9_game_d.h"

typedef struct MoveData0224C298 {
    u8 unk0[5];
    u8 kind;   /* 0x05 */
} MoveData0224C298;
typedef struct EnemyAI0224C85C {
    u8 unk0[0x2E];
    u16 moves[4];   /* 0x2E */
    u8 unk36[2];
    u8 weight[4];   /* 0x38 */
} EnemyAI0224C85C;
typedef struct MoveData0224C85C {
    u8 unk0[0x10];
    u32 rest : 30;
    u32 b30 : 1;
    u32 b31 : 1;
    u8 unk14[8];
} MoveData0224C85C;
typedef union MoveWordCA48 {
    struct {
        u32 lo : 16;
        u32 nTargets : 8;
        u32 range : 7;
        u32 fixed : 1;
    } f;
    u8 b[4];
} MoveWordCA48;
typedef struct MoveCA48 {
    u8 p0[0x10];
    MoveWordCA48 w;
} MoveCA48;

BOOL AI_RollCheck(s32 a, s32 n1, s32 b, s32 n2);
u8 AI_PickTargetByRoll(Battle *battle, s32 n, s8 *cands);
s32 func_ov02_0224C4EC(EnemyData *data);
s32 func_ov02_0224C524(Battle *battle, s8 idx, u16 move);
BOOL func_ov02_0224C7E0(Battle *battle, s32 idx);
s32 func_ov02_0224C85C(Battle *battle, s32 idx);
void func_ov02_0224CA48(Battle *battle, s8 idx, u16 move);
void func_ov02_0224CFB0(Battle *battle, s8 idx, u16 move);

static inline BOOL IsFainted(const BattleUnit *unit)
{
    return unit->core.hp <= 0;
}
static inline void SetCmdCA48(BattleCmd *out, s32 idx, u16 move, MoveCA48 *md, u8 sel)
{
    s32 k;

    out->unit = idx;
    out->move = move;
    for (k = 0; k < 5; k++) {
        if (k < md->w.f.nTargets) {
            out->targets[k] = sel;
        } else {
            out->targets[k] = 0;
        }
    }
}
/* 0x0224C298 */
/* 0x0224C298: enemy AI turn: special group command 0xFFF8, else a slot-4 special move, else flee at low HP,
   else pick a move slot and dispatch on the move kind. */
void AI_ChooseAction(Battle *battle, s8 idx) {
    BattleUnit *unit = &battle->units[idx];
    EnemyData *data = sub_02032c38(unit->unk4);
    s32 slot;
    if (func_ov02_02248638(battle, sub_02055d18(unit->unk4), 1)) {
        BattleCmd *cmd = &battle->cmd;
        cmd->unit = idx;
        cmd->move = 0xFFF8;
        return;
    }
    slot = func_ov02_0224C4EC(data);
    if (slot > 0 && func_ov02_0224C524(battle, idx, data->moves[slot]) == 1) {
        return;
    }
    if (data->unk5C == 1 && func_ov02_0224C7E0(battle, idx) == 1) {
        return;
    }
    slot = func_ov02_0224C85C(battle, idx);
    switch (((MoveData0224C298 *)sub_02032e4c(data->moves[slot]))->kind) {
    case 0:
        func_ov02_0224CA48(battle, idx, data->moves[slot]);
        break;
    case 1:
        func_ov02_0224CFB0(battle, idx, data->moves[slot]);
        break;
    case 2:
        break;
    }
}

/* 0x0224C3B4 */
/* 0x0224C3B4: TRUE if sub_02082090(n1)+1 >= a and sub_02082090(n2)+1 >= b. */
BOOL AI_RollCheck(s32 a, s32 n1, s32 b, s32 n2) {
    if (sub_02082090(n1) + 1 < a) {
        return FALSE;
    }
    return sub_02082090(n2) + 1 >= b;
}

/* 0x0224C3F8 */
/* 0x0224C3F8: pick one of 1-3 candidate units with a uniform roll; returns that unit's byte +1. */
u8 AI_PickTargetByRoll(Battle *battle, s32 n, s8 *cands) {
    BattleUnit *unit;
    u16 roll = sub_02082090(98) + 1;
    if (n == 1) {
        unit = &battle->units[cands[0]];
    } else if (n == 2) {
        if (roll <= 50) {
            unit = &battle->units[cands[0]];
        } else {
            unit = &battle->units[cands[1]];
        }
    } else {
        roll = sub_02082090(98) + 1;
        if (roll <= 33) {
            unit = &battle->units[cands[0]];
        } else if (roll <= 66) {
            unit = &battle->units[cands[1]];
        } else {
            unit = &battle->units[cands[2]];
        }
    }
    return unit->unk1;
}

/* 0x0224C4EC */
/* Returns 4 if move slot 4 holds a kind-2 move, else -1. */
s32 func_ov02_0224C4EC(EnemyData *p) {
    if (p->moves[4] != 0xFFFF && p->moves[4] != -1) {
        if (sub_0205497c(p->moves[4]) == 2) {
            return 4;
        }
    }
    return -1;
}

/* 0x0224C524 */
/* AI: finishes off the weakest unit that is at a third of its HP or less, with a target range around it. */
s32 func_ov02_0224C524(Battle *battle, s8 idx, u16 move)
{
    s32 best = -1;
    s32 i;
    BattleUnit *unit;
    s32 minHp = 9999;
    u8 bestRange;
    u8 range;
    u8 pos;
    u8 cnt;
    u8 n;
    s32 j;
    s32 total;
    u8 list[4];
    BattleCmd *cmd;

    for (unit = &battle->units[6], i = 6; i <= 11; i++, unit++) {
        if (unit->unk0 == -1) {
            continue;
        }
        if (unit->core.hp > 0 && unit->core.hp <= unit->core.maxHp / 3
            && unit->core.hp < minHp) {
            best = (s8)i;
            minHp = unit->core.hp;
        }
    }
    if (best == -1) {
        return 0;
    }
    if (AI_RollCheck(150, 220, 150, 220) == TRUE) {
        pos = battle->units[best].unk1;
        range = ((u8 *)sub_02032e4c(move))[0x13] & 0x1f;
        cnt = 0;
        for (i = 0; i < 5; i++) {
            if (range & (0x10 >> i)) {
                cnt++;
            }
        }
        if (cnt == 1) {
            range = pos;
        } else if (cnt != 5) {
            if (pos & 0x10) {
                for (i = 0; i < 5; i++) {
                    if (range & 0x10) {
                        break;
                    }
                    range <<= 1;
                }
            } else if (pos & 1) {
                for (i = 0; i < 5; i++) {
                    if (range & 1) {
                        break;
                    }
                    range >>= 1;
                }
            } else {
                for (;;) {
                    if (range & 0x10) {
                        break;
                    }
                    range <<= 1;
                }
                if (sub_02082090(0xdb) + 1 <= 0xb1) {
                    n = 6 - cnt;
                    for (i = 0; i < n; i++) {
                        if (range & pos) {
                            total = 0;
                            for (j = 6, unit = &battle->units[6]; j <= 11; unit++, j++) {
                                if (unit->unk0 == -1) {
                                    continue;
                                }
                                if (IsFainted(unit)) {
                                    continue;
                                }
                                if (unit->unk1 & range) {
                                    total += unit->core.hp;
                                }
                            }
                            /* The upper bound is a constant, so the last range with a target wins (see bugs.md). */
                            if (total > 0 && total < 50000) {
                                bestRange = range;
                            }
                        }
                        range >>= 1;
                    }
                    range = bestRange;
                } else {
                    n = 6 - cnt;
                    cnt = 0;
                    for (i = 0; i < n; i++) {
                        if (range & pos) {
                            list[cnt] = range;
                            cnt++;
                        }
                        range >>= 1;
                    }
                    range = list[sub_02082090(cnt)];
                }
            }
        }
        cmd = &battle->cmd;
        cmd->unit = idx;
        cmd->move = move;
        cmd->targets[0] = range | 0x40;
        cmd->targets[1] = cmd->targets[2] = cmd->targets[3] = cmd->targets[4] = 0;
        return 1;
    }
    return 0;
}

/* 0x0224C7E0 */
BOOL func_ov02_0224C7E0(Battle *battle, s32 idx) {
    BattleUnit *unit = &battle->units[idx];
    if (unit->core.hp <= unit->core.maxHp / 2) {
        EnemyData *data = sub_02032c38(unit->unk4);
        if (sub_02082090(100) < data->fleeChance) {
            BattleCmd *cmd = &battle->cmd;
            cmd->unit = idx;
            cmd->move = 0xFFFF;
            return TRUE;
        }
    }
    return FALSE;
}

/* 0x0224C85C */
s32 func_ov02_0224C85C(Battle *battle, s32 idx) {
    u16 acc;
    s8 list[4];
    s8 i;
    u16 sum;
    EnemyAI0224C85C *data;
    s8 *p;
    s8 k;
    s8 v;
    u16 rnd;
    s8 j;
    u16 move;
    MoveData0224C85C *md;
    BOOL ok;
    u32 bits;
    BattleUnit *u;
    s32 count;

    data = sub_02032c38(battle->units[idx].unk4);
    sum = 0;
    count = 0;
    for (i = 0; i < 4; i++) {
        move = data->moves[i];
        if (move != 0xFFFF && move != -1) {
            if (data->weight[i] >= 1 && data->weight[i] <= 0x64) {
                md = (MoveData0224C85C *)sub_02032e4c(move);
                ok = 0;
                bits = (u8)(*((u8 *)md + 0x13) & 0x1F);
                if (md->b31 == 1) {
                    if (md->b30 == 0) {
                        for (k = 0; k < 3; k++) {
                            s32 id = (&battle->unk386C[0])[k];
                            if (id != -1) {
                                u = &battle->units[id];
                                if (u->core.hp > 0 && (u->unk1 & bits) != 0) {
                                    ok = 1;
                                    break;
                                }
                            }
                        }
                    } else {
                        for (k = 0; k < 6; k++) {
                            s32 id = (&battle->unk386C[0])[6 + k];
                            if (id != -1) {
                                u = &battle->units[id];
                                if (u->core.hp > 0 && (u->unk1 & bits) != 0) {
                                    ok = 1;
                                    break;
                                }
                            }
                        }
                    }
                } else {
                    ok = 1;
                }
                if (ok == 1) {
                    list[count] = i;
                    count = (count + 1) & 0xFF;
                    sum += data->weight[i];
                }
            }
        }
    }
    rnd = sub_02082090(sum);
    acc = 0;
    j = 0;
    if (count > 0) {
        p = list;
        do {
            v = *p;
            acc += data->weight[v];
            if (rnd < acc) {
                return v;
            }
            p++;
            j++;
        } while (j < count);
    }
    return -1;
}

/* 0x0224CA48 */
/* AI target-range choice for a multi-target move: writes the BattleCmd at battle+0x3EB8. */
void func_ov02_0224CA48(Battle *battle, s8 idx, u16 move)
{
    u8 sel;
    BattleCmd *out;
    MoveCA48 *md;
    u8 mask;
    u8 cnt;
    u8 n;
    u8 best;
    u8 nc;
    u8 n2;
    u8 p;
    s32 minHp;
    s32 m;
    u8 nLv;
    u8 nAlive;
    s32 j;
    u16 sum;
    u16 bestLevel;       /* highest level so far: summed per target range, then per single unit */
    s32 i;
    s32 k;
    s8 alive[4];
    u8 cands[4];
    u8 tmp[4];

    out = &battle->cmd;
    md = sub_02032e4c(move);
    mask = md->w.b[3] & 0x1f;

    cnt = 0;
    for (k = 0; k < 5; k++) {
        if (mask & (0x10 >> k)) {
            cnt++;
        }
    }

    if (cnt == 5 || md->w.f.fixed == 1) {
        SetCmdCA48(out, idx, move, md, mask);
        return;
    }

    if (cnt > 1) {
        for (;;) {
            if (mask & 0x10) {
                break;
            }
            mask <<= 1;
        }
        best = 0;
        for (;;) {
            n = 0;
            for (k = 0; k < 3; k++) {
                s8 u = battle->unk386C[k];
                BattleUnit *bu;

                if (u == -1) {
                    continue;
                }
                bu = &battle->units[u];
                if (bu->core.hp <= 0) {
                    continue;
                }
                if (mask & bu->unk1) {
                    n++;
                }
            }
            if (best < n) {
                best = n;
                nc = 1;
                cands[0] = mask;
            } else if (best != 0 && best == n) {
                cands[nc] = mask;
                nc++;
            }
            if (mask & 1) {
                break;
            }
            mask >>= 1;
        }

        if (best > 1) {
            if (nc > 1) {
                n2 = 0;
                bestLevel = 0;
                for (i = 0; i < nc; i++) {
                    sum = 0;
                    for (j = 0; j < 3; j++) {
                        s8 u = battle->unk386C[j];
                        BattleUnit *bu;

                        if (u == -1) {
                            continue;
                        }
                        bu = &battle->units[u];
                        if (bu->core.hp <= 0) {
                            continue;
                        }
                        if (cands[i] & bu->unk1) {
                            sum += bu->core.level;
                        }
                    }
                    if (bestLevel < sum) {
                        bestLevel = sum;
                        n2 = 1;
                        tmp[0] = cands[i];
                    } else if (bestLevel == sum) {
                        tmp[n2] = cands[i];
                        n2++;
                    }
                }
                if (n2 > 1) {
                    sel = tmp[sub_02082090(n2)];
                } else {
                    sel = tmp[0];
                }
            } else {
                sel = cands[0];
            }
            if (AI_RollCheck(0x6E, 0xDC, 0x6E, 0xDC) == TRUE) {
                SetCmdCA48(out, idx, move, md, sel);
                return;
            }
        }
    }

    for (k = 0; k < 3; k++) {
        alive[k] = -1;
        cands[k] = tmp[k] = 0;
    }

    nc = 0;
    nLv = 0;
    nAlive = 0;
    bestLevel = 0;
    minHp = 9999;
    for (m = 0; m < 3; m++) {
        s8 u = battle->unk386C[m];
        BattleUnit *bu;

        if (u == -1) {
            continue;
        }
        bu = &battle->units[u];
        if (bu->core.hp <= 0) {
            continue;
        }
        if (bestLevel < bu->core.level) {
            bestLevel = bu->core.level;
            nLv = 1;
            cands[0] = bu->unk1;
        } else if (bestLevel == bu->core.level) {
            cands[nLv] = bu->unk1;
            nLv++;
        }
        if (bu->core.hp < minHp) {
            minHp = bu->core.hp;
            nc = 1;
            tmp[0] = bu->unk1;
        } else if (minHp == bu->core.hp) {
            tmp[nc] = bu->unk1;
            nc++;
        }
        alive[nAlive] = u;
        nAlive++;
    }

    cands[0] = AI_PickTargetByRoll(battle, nAlive, alive);

    if (cnt > 1) {
        sel = md->w.b[3] & 0x1f;
        p = cands[0];
        if (p & 0x10) {
            for (;;) {
                if (sel & 0x10) {
                    break;
                }
                sel <<= 1;
            }
        } else if (p & 1) {
            for (;;) {
                if (sel & 1) {
                    break;
                }
                sel >>= 1;
            }
        } else if (cnt == 2) {
            if (sub_02082090(100) & 1) {
                for (;;) {
                    if (sel & 0x10) {
                        break;
                    }
                    sel <<= 1;
                }
                p = cands[0];
                for (;;) {
                    if (p & sel) {
                        break;
                    }
                    if (sel & 1) {
                        break;
                    }
                    sel >>= 1;
                }
            } else {
                for (;;) {
                    if (sel & 1) {
                        break;
                    }
                    sel >>= 1;
                }
                p = cands[0];
                for (;;) {
                    if (p & sel) {
                        break;
                    }
                    if (sel & 0x10) {
                        break;
                    }
                    sel <<= 1;
                }
            }
        } else if (cnt == 3) {
            if (p & 8) {
                sel = 0x1C;
            } else if (p & 4) {
                sel = 0x0E;
            } else if (p & 2) {
                sel = 7;
            }
        } else {
            if (sub_02082090(100) & 1) {
                if (!(sel & 1)) {
                    sel >>= 1;
                }
            }
        }
    } else {
        sel = cands[0];
    }
    SetCmdCA48(out, idx, move, md, sel);
}

/* 0x0224CFB0 */
/* 0x0224CFB0: AI target choice for a move; writes the command (unit, move, up to 5 target masks). */
void func_ov02_0224CFB0(Battle *battle, s8 idx, u16 move) {
    u8 k;
    BattleCmd *cmd;
    MoveTargeting *md;
    u8 best;
    u8 n;
    u8 range;
    s32 i;
    u8 sel;
    u8 cnt3;
    BattleUnit *unit;
    u16 bestStat;
    s8 listC[6];
    u8 listA[5];
    u8 listB[5];

    cmd = &battle->cmd;
    md = (MoveTargeting *)sub_02032e4c(move);
    n = 0;
    range = (md->t.w.range & 0x1F);
    for (i = 0; i < 5; i++) {
        if (range & (0x10 >> i)) {
            n++;
        }
    }
    if (n == 5 || md->t.b.fixed == 1) {
        if (md->t.w.scope == 1) {
            range = battle->units[idx].unk1;
        }
        cmd->unit = idx;
        cmd->move = move;
        for (i = 0; i < 5; i++) {
            if (i < md->t.b.count) {
                cmd->targets[i] = range;
                if (md->t.b.enemy == 1) {
                    cmd->targets[i] |= 0x40;
                }
            } else {
                cmd->targets[i] = 0;
            }
        }
        return;
    }
    if (md->t.b.enemy == 0) {
        if (n > 1) {
            for (;;) {
                if (range & 0x10) {
                    break;
                }
                range <<= 1;
            }
            best = 0;
            for (;;) {
                cnt3 = 0;
                for (i = 0; i < 3; i++) {
                    s32 x = battle->formation[0][i];
                    if (x != -1) {
                        unit = &battle->units[x];
                        if (unit->core.hp > 0 && (range & unit->unk1)) {
                            cnt3++;
                        }
                    }
                }
                if (best < cnt3) {
                    best = cnt3;
                    k = 1;
                    listA[0] = range;
                } else if (best != 0 && best == cnt3) {
                    listA[k] = range;
                    k++;
                }
                if (range & 1) {
                    break;
                }
                range >>= 1;
            }
            if (best > 1) {
                if (k <= 1) {
                    sel = listA[0];
                } else {
                    sel = listA[sub_02082090(k)];
                }
                cmd->unit = idx;
                cmd->move = move;
                for (i = 0; i < 5; i++) {
                    if (i < md->t.b.count) {
                        cmd->targets[i] = sel;
                    } else {
                        cmd->targets[i] = 0;
                    }
                }
                return;
            }
        }
        {
            u8 type = md->effects[0].type;
            u8 statIdx = 0xFF;
            if (type == 5) {
                statIdx = 0;
            } else if (type == 8) {
                statIdx = 3;
            } else if (type == 7) {
                statIdx = 2;
            }
            if (statIdx != 0xFF) {
                u8 cnt = 0;
                bestStat = 0;
                for (i = 0; i < 3; i++) {
                    s32 x = battle->formation[0][i];
                    if (x != -1) {
                        UnitCore *core;
                        unit = &battle->units[x];
                        core = &unit->core;
                        if (core->hp > 0) {
                            u16 v = core->stats[statIdx][0] + core->stats[statIdx][1];
                            if (bestStat < v) {
                                bestStat = v;
                                cnt = 1;
                                listB[0] = unit->unk1;
                            } else if (bestStat == v) {
                                listB[cnt] = unit->unk1;
                                cnt++;
                            }
                        }
                    }
                }
                if (cnt <= 1) {
                    listA[0] = listB[0];
                } else {
                    listA[0] = listB[sub_02082090(cnt)];
                }
            } else {
                s32 maxLv;
                s32 minHp;
                s32 j;
                for (i = 0; i < 3; i++) {
                    listC[i] = -1;
                    listA[i] = listB[i] = 0;
                }
                k = 0;
                best = 0;
                cnt3 = 0;
                maxLv = 0;
                minHp = 9999;
                for (j = 0; j < 3; j++) {
                    s8 x = battle->formation[0][j];
                    if (x != -1) {
                        unit = &battle->units[x];
                        if (unit->core.hp > 0) {
                            if (maxLv <= unit->core.level) {
                                maxLv = unit->core.level;
                                listA[best] = unit->unk1;
                                best++;
                            }
                            if (unit->core.hp <= minHp) {
                                minHp = unit->core.hp;
                                listB[k] = unit->unk1;
                                k++;
                            }
                            listC[cnt3] = x;
                            cnt3++;
                        }
                    }
                }
                if (md->effects[0].type == 6 || md->effects[0].type == 0xC) {
                    s32 mode = 0;
                    if (sub_02082090(0x7C) + 1 <= 0x50) {
                        mode = 1;
                    }
                    if (mode == 0) {
                        if (sub_02082090(0x7C) + 1 <= 0x41) {
                            mode = 2;
                        }
                    }
                    if (mode == 0) {
                        if (sub_02082090(0x7C) + 1 <= 0x50) {
                            mode = 1;
                        }
                    }
                    if (mode == 0) {
                        if (sub_02082090(0x7C) + 1 <= 0x41) {
                            mode = 2;
                        }
                    }
                    if (mode == 0) {
                        listA[0] = AI_PickTargetByRoll(battle, cnt3, listC);
                    } else if (mode == 1) {
                        listA[0] = listA[sub_02082090(best)];
                    } else if (mode == 2) {
                        listA[0] = listB[sub_02082090(k)];
                    }
                } else {
                    listA[0] = listA[sub_02082090(best)];
                }
            }
        }
    } else {
        if (n > 1) {
            for (;;) {
                if (range & 0x10) {
                    break;
                }
                range <<= 1;
            }
            best = 0;
            for (;;) {
                cnt3 = 0;
                unit = &battle->units[6];
                for (i = 6; i <= 11; i++) {
                    if (unit->unk0 != -1 && unit->core.hp > 0 && (range & unit->unk1)) {
                        cnt3++;
                    }
                    unit++;
                }
                if (best < cnt3) {
                    best = cnt3;
                    k = 1;
                    listA[0] = range;
                } else if (best != 0 && best == cnt3) {
                    listA[k] = range;
                    k++;
                }
                if (range & 1) {
                    break;
                }
                range >>= 1;
            }
            if (best > 1) {
                if (k <= 1) {
                    sel = listA[0];
                } else {
                    sel = listA[sub_02082090(k)];
                }
                cmd->unit = idx;
                cmd->move = move;
                for (i = 0; i < 5; i++) {
                    if (i < md->t.b.count) {
                        cmd->targets[i] = sel | 0x40;
                    } else {
                        cmd->targets[i] = 0;
                    }
                }
                return;
            }
        }
        {
            u8 type = md->effects[0].type;
            u8 statIdx = 0xFF;
            if (type == 5) {
                statIdx = 0;
            } else if (type == 8) {
                statIdx = 3;
            } else if (type == 7) {
                statIdx = 2;
            } else if (type == 6) {
                statIdx = 1;
            }
            if (statIdx != 0xFF) {
                bestStat = 9999;
                best = 0;
                unit = &battle->units[6];
                for (i = 6; i <= 11; i++) {
                    if (unit->unk0 != -1) {
                        UnitCore *core = &unit->core;
                        if (core->hp > 0) {
                            u16 v = core->stats[statIdx][0] + core->stats[statIdx][1];
                            if (bestStat > v) {
                                bestStat = v;
                                listB[0] = unit->unk1;
                                best = 1;
                            } else if (v == bestStat) {
                                listB[best] = unit->unk1;
                                best++;
                            }
                        }
                    }
                    unit++;
                }
            } else if (type == 9) {
                best = 0;
                bestStat = 0;
                unit = &battle->units[6];
                for (i = 6; i <= 11; i++) {
                    if (unit->unk0 != -1) {
                        s32 hp = unit->core.hp;
                        if (hp > 0) {
                            if (bestStat < hp) {
                                bestStat = hp;
                                best = 1;
                                listB[0] = unit->unk1;
                            } else if (bestStat == hp) {
                                listB[best] = unit->unk1;
                                best++;
                            }
                        }
                    }
                    unit++;
                }
            }
            if (best <= 1) {
                listA[0] = listB[0];
            } else {
                listA[0] = listB[sub_02082090(best)];
            }
        }
    }
    if (n > 1) {
        u8 a;
        k = (md->t.w.range & 0x1F);
        if (listA[0] & 0x10) {
            for (;;) {
                if (k & 0x10) {
                    break;
                }
                k <<= 1;
            }
        } else if (listA[0] & 1) {
            for (;;) {
                if (k & 1) {
                    break;
                }
                k >>= 1;
            }
        } else if (n == 2) {
            if (sub_02082090(100) & 1) {
                for (;;) {
                    if (k & 0x10) {
                        break;
                    }
                    k <<= 1;
                }
                a = listA[0];
                for (;;) {
                    if (a & k) {
                        break;
                    }
                    if (k & 1) {
                        break;
                    }
                    k >>= 1;
                }
            } else {
                for (;;) {
                    if (k & 1) {
                        break;
                    }
                    k >>= 1;
                }
                a = listA[0];
                for (;;) {
                    if (a & k) {
                        break;
                    }
                    if (k & 0x10) {
                        break;
                    }
                    k <<= 1;
                }
            }
        } else if (n == 3) {
            if (listA[0] & 8) {
                k = 0x1C;
            } else if (listA[0] & 4) {
                k = 0xE;
            } else if (listA[0] & 2) {
                k = 7;
            }
        } else {
            if (sub_02082090(100) & 1) {
                if (!(k & 1)) {
                    k >>= 1;
                }
            }
        }
    } else {
        k = listA[0];
    }
    cmd->unit = idx;
    cmd->move = move;
    for (i = 0; i < 5; i++) {
        if (i < md->t.b.count) {
            cmd->targets[i] = k;
            if (md->t.b.enemy == 1) {
                cmd->targets[i] |= 0x40;
            }
        } else {
            cmd->targets[i] = 0;
        }
    }
}
