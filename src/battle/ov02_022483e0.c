/* Overlay 2, file 022483E0: how one battle action is resolved, made from
 * src\ov02\func_<ADDR>.c: 21 functions 0x022483E0-0x0224C298. Own data: .bss 0225ED04. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov02.h"

/* Percent roll used by the status checks. Must be an inline function: it is what makes the
   compiler materialise the bool (movgt #1 / movle #0 / cmp #0) seen in 0x02248528. */
static inline BOOL Battle_Chance(s32 chance) {
    return chance > BattleRand(101);
}
BOOL Battle_TryEscape(Battle *battle, s32 idx);          /* 0x0224BAC8 */
BOOL Battle_UnitHasTrait(Battle *battle, s32 idx, s32 type);   /* 0x0224BBB8 */
s16 Battle_MpCostAfterTraits(Battle *battle, s32 idx, s16 cost);   /* 0x0224BC0C */
u8 func_ov02_0224BC48(Battle *battle, s32 idx, u8 value);
s32 Battle_ElementTraitReduction(Battle *battle, s32 idx, s32 element, s32 dmg);   /* 0x0224BC78 */
void func_ov02_0224BD28(UnitCore *core, DigimonData *party);
void func_ov02_0224BDE4(UnitCore *core, DigimonData *party);
void func_ov02_0224BE38(Battle *battle, u16 id);
void func_ov02_0224BED8(UnitCore *core, BattleHit *hit);

/* .bss 0x0225ED04: [0] target HP before, [1] counter damage, [2] attack flag, [3], [4] */
s32 data_ov02_0225ED04[5];

/* Inline helpers: the calls below show up in the ROM as materialised bools
   (mov #1 / mov #0 / cmp), which CodeWarrior only does for inlined functions. */
static inline BOOL Battle_Roll(s32 chance, s32 n) {
    return chance > BattleRand(n);
}
static inline BOOL Battle_FlagSet(s32 mask) {
    return (sub_0205487c() & mask) != 0;
}
static inline BOOL Battle_FlagClear(s32 mask) {
    return (sub_0205487c() & mask) == 0;
}
static inline BOOL Battle_RollEff(MoveData *m, s32 e, s32 n) {
    return m->effects[e].value > BattleRand(n);
}
static inline BOOL Battle_ElemMatch(u8 elems, u8 bit) {
    return elems & bit;
}
/* Drop table that 020CE888 returns */
typedef struct DropEntry0224B6D4 {
    s16 weight;
    s16 val;
} DropEntry0224B6D4;
/* Trait record that 02032E70 returns */
typedef struct TraitData0224B93C {
    u16 unk0;
    u16 stack;   /* 0x2: 0 = take the max, else add */
    u8 type;     /* 0x4 */
    u8 pct;      /* 0x5 */
    s16 value;   /* 0x6 */
} TraitData0224B93C;

/* 0x022483E0 */
/* 0x022483E0: count down the unit's buff; when it expires clear it and its stat modifier (mod1).
   Buff ids 0..11 -> stats[id/2]; 0x18/0x19 -> resistances 1..7; 0x1A -> none. For a multi-unit enemy group
   (lead species only) it loops 6 times but never advances the pointer (as in the ROM). Returns the expired id
   or 0xFF. */
u8 Battle_TickBuff(Battle *battle, s32 idx) {
    u8 buff;
    UnitCore *core;
    BattleUnit *unit;
    s32 i;
    s32 n;
    s32 k;

    unit = &battle->units[idx];
    core = &unit->core;
    buff = core->buff;
    if (buff != 0xFF) {
        if (core->buffTurns == 0) {
            if (sub_02055ca0(core->species) >= 2) {
                if (core->species == sub_02055d18(core->species)) {
                    unit = &battle->units[6];
                    n = 6;
                } else {
                    return 0xFF;
                }
            } else {
                n = 1;
            }
            for (i = 0; i < n; i++) {
                core = &unit->core;
                core->buff = 0xFF;
                if (buff == 0x18 || buff == 0x19) {
                    for (k = 7; k < 14; k++) {
                        core->stats[k][1] = 0;
                    }
                } else if (buff != 0x1A) {
                    core->stats[buff / 2][1] = 0;
                }
            }
            return buff;
        }
        core->buffTurns--;
    }
    return 0xFF;
}

/* 0x022484DC */
/* 0x022484DC: count down the unit's ailment; returns the ailment id when it wears off, else 0xFF. */
u8 Battle_TickAilment(Battle *battle, s32 idx) {
    BattleUnit *unit = &battle->units[idx];
    u8 ailment = unit->core.ailment;
    if (ailment != 0xFF) {
        if (unit->core.ailmentTurns == 0) {
            unit->core.ailment = 0xFF;
            unit->core.unk5A = 0;
            return ailment;
        }
        unit->core.ailmentTurns--;
    }
    return 0xFF;
}

/* 0x02248528 */
/* 0x02248528: ailment turn override. Confusion (1) acts if friendship-25 > BattleRand(101),
   paralysis (3) if 20 > BattleRand(101), sleep (4) never; returns the override command or 0. */
s32 Battle_StatusActionOverride(Battle *battle, s32 idx) {
    BattleUnit *unit = &battle->units[idx];
    s32 cmd;
    s32 chance = unit->core.friendship;
    switch (unit->core.ailment) {
    case 1:
        chance -= 25;
        cmd = 0xFFFA;
        break;
    case 3:
        chance = 20;
        cmd = 0xFFFB;
        break;
    case 4:
        chance = 0;
        cmd = 0xFFFC;
        break;
    case 0:
    case 2:
    default:
        cmd = 0;
        break;
    }
    if (cmd != 0) {
        if (chance <= 0 || !Battle_Chance(chance)) {
            return cmd;
        }
    }
    return 0;
}

/* 0x022485D4 */
s32 func_ov02_022485D4(Battle *battle, s32 idx) {
    sub_02030714(battle->units[idx].core.species);
    return 0;
}

/* 0x022485F4 */
/* 0x022485F4: player units with friendship < 33 refuse 25% of turns (returns command 0xFFFD). */
s32 Battle_CheckDisobey(Battle *battle, s32 idx) {
    s32 friendship = battle->units[idx].core.friendship;
    if (idx <= 5 && friendship < 33 && BattleRand(4) == 0) {
        return 0xFFFD;
    }
    return 0;
}

/* 0x02248638 */
#define HP_BELOW(pct) (f->core.hp < f->core.maxHp * (pct) / 100)
s32 func_ov02_02248638(Battle *battle, s32 species, s32 peek)
{
    BattleUnit *f = &battle->units[battle->cmd.unit];
    s32 action = 0;

    if (battle->cmd.unit > 5 && sub_02055ca0(sub_02055d18(species)) >= 2) {
        switch (sub_02055d18(species)) {
        case 0x1F6:
        case 0x22B:
        case 0x22E:
            if (battle->phase == 0 && HP_BELOW(50)) {
                action = 1;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x1F9:
        case 0x1FC:
            if (battle->phase == 0 && HP_BELOW(60)) {
                action = 7;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x1FF:
            if (battle->phase == 0 && HP_BELOW(80)) {
                action = 5;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(40)) {
                action = 7;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x202:
            if (battle->phase == 0 && HP_BELOW(80)) {
                action = 9;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(60)) {
                action = 13;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 2 && HP_BELOW(40)) {
                action = 11;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x206:
        case 0x209:
            if (battle->phase == 0 && HP_BELOW(70)) {
                action = 1;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(40)) {
                action = 5;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x20C:
        case 0x20F:
            if (battle->phase == 0 && HP_BELOW(70)) {
                action = 1;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(40)) {
                action = 3;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x212:
        case 0x2B3:
            if (battle->phase == 0 && HP_BELOW(80)) {
                action = 1;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(50)) {
                action = 11;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 2 && HP_BELOW(30)) {
                action = 5;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x215:
        case 0x2B9:
            if (battle->phase == 0 && HP_BELOW(90)) {
                action = 9;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(70)) {
                action = 9;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 2 && HP_BELOW(50)) {
                action = 7;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x218:
        case 0x21A:
            if (battle->phase == 0 && HP_BELOW(80)) {
                action = 1;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(60)) {
                action = 3;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 2 && HP_BELOW(40)) {
                action = 5;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        }
    }
    return action;
}

/* 0x02248DDC: resolve the queued command of unit `idx` into battle->res
   (special commands, items, attack moves with the damage formula, support/status moves). */
void Battle_ResolveAction(Battle *battle, s8 idx) {
    DigimonData partyA;
    DigimonData partyT;
    u8 isEnemy;
    BOOL ok;
    u8 hitIdx;
    u8 crit;
    BOOL immune;
    s32 curHp;
    s32 aSpi;
    s32 tSpi;
    s32 acc;
    s32 flat;
    BattleCmd *cmd;
    BattleResult *res;
    BattleUnit *target;
    BattleHit *row;
    u8 enemyGuard;
    u8 playerGuard;
    BattleUnit *unit;
    u8 n;
    long t;
    s32 jj;
    BattleHit *hrow;
    BattleHit *hit;
    u8 ail;
    s32 ii;
    s32 i;
    float atk;
    s32 count;
    s32 achance;
    u8 bit3;
    s32 tIdx;
    s32 bonus;
    u8 buff;
    s32 stat;
    UnitCore *tcore;
    MoveData *md;
    s32 dmg;
    u8 turns;
    s32 k;
    s32 j;
    UnitCore *core;
    u16 move;

    data_ov02_0225ED04[4] = 0;
    data_ov02_0225ED04[2] = 0;
    data_ov02_0225ED04[3] = 0;
    cmd = &battle->cmd;
    res = &battle->res;
    for (t = 0, hrow = res->hits[0]; t < 5; hrow += 12, t++) {
        res->masks[t] = 0;
        res->hpDrain[t] = 0;
        res->mpDrain[t] = 0;
        res->counter[t] = 0;
        for (jj = 0, hit = hrow; jj < 12; jj++, hit++) {
            hit->id = -1;
            hit->result = 0xFF;
            hit->hpDelta = 0;
            hit->mpDelta = 0;
            hit->unkE = 0;
            hit->unk10 = 0;
            hit->ailment = 0xFF;
            hit->cured = 0xFF;
            hit->buff = 0xFF;
            hit->unk8 = 0;
        }
    }
    ail = 0xFF;
    res->unit = cmd->unit;
    res->move = cmd->move;
    for (k = 0; k < 12; k++) {
        if (cmd->unit == battle->guardUnit[k]) {
            battle->guard[k] = 0;
            battle->guardUnit[k] = 0xFF;
        }
    }
    enemyGuard = 0;
    for (i = 6; i < 11; i++) {
        enemyGuard |= battle->guard[i];
    }
    playerGuard = 0;
    for (i = 0; i < 5; i++) {
        playerGuard |= battle->guard[i];
    }
    unit = &battle->units[cmd->unit];
    core = &unit->core;
    move = cmd->move;

    if (move == 0xFFF8) {
        u8 a;
        u8 c;
        s32 flags = func_ov02_02248638(battle, sub_02055d18(core->species), 0);
        if (flags & 1) {
            cmd->move = 0xFFF8;
            for (i = 0; i < 16; i++) {
                s16 tmp;
                a = BattleRand(0x100) & 7;
                c = BattleRand(0x100) & 7;
                tmp = core->stats[6 + a][0];
                core->stats[6 + a][0] = core->stats[6 + c][0];
                core->stats[6 + c][0] = tmp;
            }
        }
        if (flags & 2) {
            core->stats[0][0] += core->stats[0][0] / 10;
        }
        if (flags & 4) {
            core->stats[1][0] += core->stats[1][0] / 10;
        }
        if (flags & 8) {
            core->stats[2][0] += core->stats[2][0] / 10;
        }
        cmd->move = 0xFFF8;
        res->move = cmd->move;
        return;
    }
    if (move == 0xFFFF) {
        if (idx <= 5) {
            if (Battle_FlagSet(5)) {
                res->hits[0][0].result = 8;
                return;
            }
            if (Battle_TryEscape(battle, idx) == TRUE) {
                res->hits[0][0].result = 7;
                return;
            }
            res->hits[0][0].result = 8;
            return;
        }
        res->hits[0][0].result = 7;
        return;
    }
    if (move == 0xFFF7) {
        if (Battle_FlagClear(0x40)) {
            for (i = 0; i < 5; i++) {
                if (battle->guardUnit[i] == 0xFF) {
                    battle->guard[i] = cmd->unkB;
                    battle->guardUnit[i] = cmd->unit;
                    return;
                }
            }
            return;
        }
        if (idx <= 5) {
            for (i = 0; i < 5; i++) {
                if (battle->guardUnit[i] == 0xFF) {
                    battle->guard[i] = cmd->unkB;
                    battle->guardUnit[i] = cmd->unit;
                    return;
                }
            }
            return;
        }
        for (i = 6; i < 11; i++) {
            if (battle->guardUnit[i] == 0xFF) {
                battle->guard[i] = cmd->unkB;
                battle->guardUnit[i] = cmd->unit;
                return;
            }
        }
        return;
    }
    if (move == 0xFFF9) {
        BattleUnit *p;
        if (idx <= 5) {
            p = &battle->units[0];
            for (j = 0; j < 5; j++, p++) {
                if (p->core.hp != 0) {
                    p->core.hp = 0;
                }
            }
            return;
        }
        for (j = 6, p = &battle->units[j]; j < 11; j++, p++) {
            if (p->core.hp != 0) {
                p->core.hp = 0;
            }
        }
        return;
    }
    if (move >= 0xFFFA && move <= 0xFFFE) {
        return;
    }

    if (!(move & 0x8000)) {
        unit = &battle->units[cmd->unit]; /* fo150: repeated so unit is a CSE temp (spill-slot order) */
        isEnemy = cmd->unit > 5;
        if (unit->core.maxMp > 0) {
            md = sub_02032e4c(move);
            unit->core.mp -= Battle_MpCostAfterTraits(battle, cmd->unit, md->mpCost);
            core = &unit->core;
            for (i = 0; i < 7; i++) {
                if (core->moves[i].id != -1) {
                    if (((MoveData *)sub_02032e4c(core->moves[i].id))->mpCost <= unit->core.mp) {
                        core->moves[i].noMp = 0;
                    } else {
                        core->moves[i].noMp = 1;
                    }
                }
            }
        }
        md = sub_02032e4c(cmd->move);
        data_ov02_0225ED04[4] = 0;
        if (md->flag28 + md->flag27 + md->flag26 + md->flag25 + md->flag24 > 1) {
            data_ov02_0225ED04[4]++;
        }

        if (md->kind == 0) {
            /* ---- attack moves ---- */
            u8 level;
            float base;
            u8 element;

            data_ov02_0225ED04[2] = 1;
            data_ov02_0225ED04[0] = unit->core.hp;
            if (battle->unk5755 == 1) {
                BattleUnit *p = &battle->units[6];
                for (ii = 6; ii <= 11; ii++) {
                    if (p->unk0 != -1 && p->core.species == sub_02055d18(p->core.species)) {
                        data_ov02_0225ED04[0] = p->core.hp;
                        break;
                    }
                    p++;
                }
            }
            base = (float)(unit->core.stats[0][0] + unit->core.stats[0][1] + unit->core.stats[0][2]) +
                  0.75f * (float)(unit->core.stats[2][0] + unit->core.stats[2][1] + unit->core.stats[2][2]);
            if (Battle_FlagSet(0x40)) {
                base *= 1.2f;
            }
            level = unit->core.level;
            atk = base * (1.0f + (float)level / 400.0f) / 4.0f;
            atk = atk * (2.0f + (float)md->effects[0].value / 14.0f);

            crit = unit->core.critBonus + md->crit;
            flat = unit->core.flatDamage;
            acc = (unit->core.stats[4][0] + unit->core.stats[4][1] + md->accuracy) * 10;
            acc += level * 10 / 5;
            element = md->element;
            n = 0;
            for (t = 0; t < 5; t++) {
                u8 em1;

                data_ov02_0225ED04[3] = 0;
                data_ov02_0225ED04[1] = 0;
                if (cmd->targets[t] == 0) {
                    return;
                }
                res->hpDrain[n] = 0;
                res->mpDrain[n] = 0;
                res->counter[n] = 0;
                for (i = 0; i < 6; i++) {
                    res->counterUnits[n][i] = -1;
                }
                if (isEnemy == 0) {
                    count = 6;
                } else {
                    count = 3;
                }
                hitIdx = 0;
            retry:
                for (jj = 0; jj < count; jj++) {
                    u8 mask;

                    if (isEnemy == 0) {
                        tIdx = battle->formation[1][jj];
                    } else {
                        tIdx = battle->formation[0][jj];
                    }
                    if (tIdx == -1) {
                        continue;
                    }
                    target = &battle->units[tIdx];
                    if (target->unk0 == -1) {
                        continue;
                    }
                    tcore = &target->core;
                    ok = FALSE;
                    mask = cmd->targets[t];
                    if (target->unk1 & mask) {
                        if (isEnemy == 0 && battle->unk5755 == 1) {
                            BattleUnit *p = &battle->units[6];
                            for (i = 6; i <= 11; i++) {
                                if (p->unk0 != -1 && p->core.species == sub_02055d18(p->core.species)) {
                                    if (p->core.hp > 0) {
                                        ok = TRUE;
                                    }
                                    break;
                                }
                                p++;
                            }
                        } else if (tcore->hp > 0) {
                            ok = TRUE;
                        } else if (mask == 0x10 || mask == 8 || mask == 4 || mask == 2 || mask == 1) {
                            s32 kk;
                            for (kk = t; kk < 5; kk++) {
                                u8 m2 = cmd->targets[t + kk];
                                if (m2 == 0) {
                                    break;
                                }
                                if (mask != m2) {
                                    cmd->targets[t] = m2;
                                    goto retry;
                                }
                            }
                            if (isEnemy == 0) {
                                for (i = 0; i < count; i++) {
                                    s32 x = battle->formation[1][i];
                                    if (x != -1 && battle->units[x].unk0 != -1 && battle->units[x].core.hp > 0) {
                                        cmd->targets[t] = battle->units[x].unk1;
                                        goto retry;
                                    }
                                }
                            } else {
                                for (i = 0; i < count; i++) {
                                    s32 x = battle->formation[0][i];
                                    if (x != -1 && battle->units[x].unk0 != -1 && battle->units[x].core.hp > 0) {
                                        cmd->targets[t] = battle->units[x].unk1;
                                        goto retry;
                                    }
                                }
                            }
                        } else {
                            ail = 0;
                            if (isEnemy == 0) {
                                for (i = 0; i < count; i++) {
                                    s32 x = battle->formation[1][i];
                                    if (battle->units[x].core.hp > 0 && (mask & battle->units[x].unk1)) {
                                        ail++;
                                    }
                                }
                                if (ail != 0) {
                                } else {
                                    break;
                                }
                            } else {
                                for (i = 0; i < count; i++) {
                                    s32 x = battle->formation[0][i];
                                    if (battle->units[x].core.hp > 0 && (mask & battle->units[x].unk1)) {
                                        ail++;
                                    }
                                }
                                if (ail == 0) {
                                    break;
                                }
                            }
                        }
                    }
                    if (tcore->ailment == 2) {
                        tcore->ailmentTurns = 0;
                        tcore->unk5A = 0;
                        ok = FALSE;
                    }
                    if (ok != TRUE) {
                        continue;
                    }
                    hit = &res->hits[n][hitIdx];
                    hit->id = target->unk0;
                    achance = (tcore->stats[5][0] + tcore->stats[5][1]) * 10;
                    achance += unit->core.level * 10 / 5;
                    achance = acc * (1000 - achance) / 1000;
                    bit3 = 1 << md->element;
                    if (Battle_ElemMatch(((BaseDigimon *)sub_02032ba4(unit->core.species))->elements, bit3)) {
                        achance += 20;
                    }
                    if ((u8)Battle_Roll(achance, 1000) == TRUE) {
                        float def;
                        float k2;
                        def = (float)(tcore->stats[1][0] + tcore->stats[1][1] + tcore->stats[1][2]) +
                              (float)(tcore->stats[2][0] + tcore->stats[2][1] + tcore->stats[2][2]) / 2.0f;
                        k2 = (float)md->effects[0].value / 64.0f;
                        k2 += 0.4f;
                        dmg = (s32)(atk - def * k2);
                        bit3 = 1 << md->element;
                        if (Battle_ElemMatch(((BaseDigimon *)sub_02032ba4(unit->core.species))->elements, bit3)) {
                            dmg = dmg * 115 / 100;
                        }
                        dmg -= dmg * ((tcore->stats[element + 6][0] + tcore->stats[element + 6][1] - 500) * 100 / 1000) / 100;
                        if (dmg < 0) {
                            dmg = 1;
                        }
                        dmg -= Battle_ElementTraitReduction(battle, tIdx, md->element, dmg);
                        bonus = 0;
                        if (flat != 0) {
                            bonus += flat;
                        }
                        bit3 = 1 << md->element;
                        if (Battle_ElemMatch(((BaseDigimon *)sub_02032ba4(unit->core.species))->elements, bit3)) {
                            crit += 5;
                        }
                        if (Battle_Roll(crit, 100) == TRUE) {
                            hit->result = 1;
                            bonus += dmg / 2;
                        } else {
                            hit->result = 0;
                            if (isEnemy == 0) {
                                if (target->unk1 & enemyGuard) {
                                    dmg /= 2;
                                }
                            } else {
                                if (target->unk1 & playerGuard) {
                                    dmg /= 2;
                                }
                            }
                        }
                        dmg += bonus + (dmg * (BattleRand(11) + 95) / 100 - dmg);
                        if (dmg <= 0) {
                            dmg = 1;
                        }
                        if (dmg > 9999) {
                            dmg = 9999;
                        }
                        if (md->effects[0].type == 2 || md->effects[1].type == 2) {
                            if (md->effects[0].type == 2) {
                                s32 v = dmg * md->effects[0].value / 100;
                                s32 hp = tcore->hp;
                                if (hp < v) {
                                    v = hp;
                                }
                                res->hpDrain[n] += v;
                            } else {
                                s32 v = dmg * md->effects[1].value / 100;
                                s32 hp = tcore->hp;
                                if (hp < v) {
                                    v = hp;
                                }
                                res->hpDrain[n] += v;
                            }
                        } else if (md->effects[0].type == 3 || md->effects[1].type == 3) {
                            if (md->effects[0].type == 3) {
                                s32 v = dmg * md->effects[0].value / 100;
                                s32 mp = tcore->mp;
                                if (mp >= 0 && mp < v) {
                                    v = mp;
                                }
                                res->mpDrain[n] += v;
                            } else {
                                s32 v = dmg * md->effects[1].value / 100;
                                s32 mp = tcore->mp;
                                if (mp >= 0 && mp < v) {
                                    v = mp;
                                }
                                res->mpDrain[n] += v;
                            }
                        }
                        hit->hpDelta = -dmg;
                        if (tIdx >= 6 && battle->unk5755 == 1) {
                            BattleUnit *p = &battle->units[6];
                            for (ii = 6; ii <= 11; ii++) {
                                if (p->unk0 != -1 && p->core.species == sub_02055d18(p->core.species)) {
                                    curHp = p->core.hp;
                                    break;
                                }
                                p++;
                            }
                        } else {
                            curHp = tcore->hp;
                        }
                        if (dmg + res->hpDrain[n] < curHp) {
                            u8 e;

                            if (tcore->ailment == 4) {
                                hit->cured = 4;
                            }
                            if (tcore->buff == 0x1A && Battle_Roll(50, 100) == TRUE) {
                                s32 v = dmg * tcore->buffValue / 100;
                                if (v <= 0) {
                                    v = 1;
                                }
                                res->counter[n] -= v;
                                data_ov02_0225ED04[1] = res->counter[n] < 0 ? -res->counter[n] : res->counter[n];
                                for (i = 0; i < 6; i++) {
                                    if (res->counterUnits[n][i] == -1) {
                                        res->counterUnits[n][i] = tIdx;
                                        break;
                                    }
                                }
                            }
                            dmg = 0;
                            if ((md->effects[0].type >= 4 && md->effects[0].type <= 8) || md->effects[0].type >= 0x15 ||
                                (md->effects[1].type >= 4 && md->effects[1].type <= 8) || md->effects[1].type >= 0x15) {
                                u8 which = 0;
                                u8 e2;
                                buff = 0xFF;
                                for (e2 = 0; e2 < 2; e2++) {
                                    if (md->effects[e2].type == 5) {
                                        which = e2;
                                        stat = tcore->stats[0][0];
                                        if (md->effects[e2].value > 0) {
                                            buff = 0;
                                        } else {
                                            buff = 1;
                                        }
                                        turns = md->duration;
                                        dmg = 100;
                                        break;
                                    } else if (md->effects[e2].type == 6) {
                                        which = e2;
                                        stat = tcore->stats[1][0];
                                        if (md->effects[e2].value > 0) {
                                            buff = 2;
                                        } else {
                                            buff = 3;
                                        }
                                        turns = md->duration;
                                        dmg = 100;
                                        break;
                                    } else if (md->effects[e2].type == 7) {
                                        which = e2;
                                        stat = tcore->stats[2][0];
                                        if (md->effects[e2].value > 0) {
                                            buff = 4;
                                        } else {
                                            buff = 5;
                                        }
                                        turns = md->duration;
                                        dmg = 100;
                                        break;
                                    } else if (md->effects[e2].type == 8) {
                                        which = e2;
                                        stat = tcore->stats[3][0];
                                        if (md->effects[e2].value > 0) {
                                            buff = 6;
                                        } else {
                                            buff = 7;
                                        }
                                        turns = md->duration;
                                        dmg = 100;
                                        break;
                                    } else if (md->effects[e2].type == 4) {
                                        which = e2;
                                        turns = md->duration;
                                        em1 = element - 1;
                                        if (md->effects[e2].value > 0) {
                                            buff = em1 * 2 + 8;
                                        } else {
                                            buff = em1 * 2 + 9;
                                        }
                                        stat = tcore->stats[em1 + 7][0];
                                        dmg = 100;
                                        break;
                                    } else if (md->effects[e2].type >= 0x15) {
                                        switch (md->effects[e2].type) {
                                        case 0x15:
                                            stat = tcore->stats[6][0];
                                            turns = md->duration;
                                            if (md->effects[e2].value > 0) {
                                                buff = 0xA;
                                            } else {
                                                buff = 0xB;
                                            }
                                            dmg = 100;
                                            which = e2;
                                            break;
                                        case 0x16:
                                            stat = tcore->stats[8][0];
                                            turns = md->duration;
                                            if (md->effects[e2].value > 0) {
                                                buff = 0xE;
                                            } else {
                                                buff = 0xF;
                                            }
                                            dmg = 100;
                                            which = e2;
                                            break;
                                        case 0x17:
                                            stat = tcore->stats[12][0];
                                            turns = md->duration;
                                            if (md->effects[e2].value > 0) {
                                                buff = 0x12;
                                            } else {
                                                buff = 0x13;
                                            }
                                            dmg = 100;
                                            which = e2;
                                            break;
                                        case 0x18:
                                            stat = tcore->stats[10][0];
                                            turns = md->duration;
                                            if (md->effects[e2].value > 0) {
                                                buff = 0x14;
                                            } else {
                                                buff = 0x15;
                                            }
                                            dmg = 100;
                                            which = e2;
                                            break;
                                        case 0x19:
                                            stat = tcore->stats[7][0];
                                            turns = md->duration;
                                            if (md->effects[e2].value > 0) {
                                                buff = 8;
                                            } else {
                                                buff = 9;
                                            }
                                            dmg = 100;
                                            which = e2;
                                            break;
                                        case 0x1A:
                                            stat = tcore->stats[9][0];
                                            turns = md->duration;
                                            if (md->effects[e2].value > 0) {
                                                buff = 0x16;
                                            } else {
                                                buff = 0x17;
                                            }
                                            dmg = 100;
                                            which = e2;
                                            break;
                                        case 0x1B:
                                            stat = tcore->stats[11][0];
                                            turns = md->duration;
                                            if (md->effects[e2].value > 0) {
                                                buff = 0xC;
                                            } else {
                                                buff = 0xD;
                                            }
                                            dmg = 100;
                                            which = e2;
                                            break;
                                        case 0x1C:
                                            stat = tcore->stats[13][0];
                                            turns = md->duration;
                                            if (md->effects[e2].value > 0) {
                                                buff = 0x10;
                                            } else {
                                                buff = 0x11;
                                            }
                                            dmg = 100;
                                            which = e2;
                                            break;
                                        }
                                    }
                                }
                                if (which == 0) {
                                    if (Battle_Roll(dmg, 100) == TRUE) {
                                        if (md->effects[0].isPercent == 0) {
                                            stat = md->effects[0].value;
                                        } else {
                                            stat = stat * md->effects[0].value / 100;
                                        }
                                        hit->buff = buff;
                                        hit->buffValue = stat;
                                        hit->buffTurns = turns;
                                        func_ov02_0224BED8(tcore, hit);
                                        if (hitIdx < 11 && res->hits[n][hitIdx].id != -1) {
                                            hitIdx++;
                                        }
                                        hit = &res->hits[n][hitIdx];
                                    }
                                } else {
                                    if (Battle_Roll(dmg, 100) == TRUE) {
                                        if (md->effects[1].isPercent == 0) {
                                            stat = md->effects[1].value;
                                        } else {
                                            stat = stat * md->effects[1].value / 100;
                                        }
                                        hit->buff = buff;
                                        hit->buffValue = stat;
                                        hit->buffTurns = turns;
                                        func_ov02_0224BED8(tcore, hit);
                                        if (hitIdx < 11 && res->hits[n][hitIdx].id != -1) {
                                            hitIdx++;
                                        }
                                        hit = &res->hits[n][hitIdx];
                                    }
                                }
                            } else {
                                u8 e2;
                                e2 = 0;
                                ail = 0xFF;
                                dmg = 0;
                                for (; e2 < 2; e2++) {
                                    if (md->effects[e2].type == 0xD) {
                                        ail = 3;
                                        if (Battle_UnitHasTrait(battle, tIdx, 0x1E) == TRUE ||
                                            Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                            dmg = 0;
                                        } else {
                                            dmg = md->effects[e2].value - tcore->wards[3];
                                        }
                                        turns = md->duration;
                                        if (tcore->ailment != 0xFF && tcore->ailment != 3) {
                                            dmg = 0;
                                        }
                                        break;
                                    } else if (md->effects[e2].type == 0xB) {
                                        ail = 1;
                                        if (Battle_UnitHasTrait(battle, tIdx, 0x1F) == TRUE ||
                                            Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                            dmg = 0;
                                        } else {
                                            dmg = md->effects[e2].value - tcore->wards[1];
                                        }
                                        turns = md->duration;
                                        if (tcore->ailment != 0xFF && tcore->ailment != 1) {
                                            dmg = 0;
                                        }
                                        break;
                                    } else if (md->effects[e2].type == 0xC) {
                                        ail = 0;
                                        if (Battle_UnitHasTrait(battle, tIdx, 0x1D) == TRUE ||
                                            Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                            dmg = 0;
                                        } else {
                                            dmg = md->effects[e2].value - tcore->wards[0];
                                        }
                                        turns = md->duration;
                                        break;
                                    } else if (md->effects[e2].type == 0xE) {
                                        ail = 4;
                                        if (Battle_UnitHasTrait(battle, tIdx, 0x20) == TRUE ||
                                            Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                            dmg = 0;
                                        } else {
                                            dmg = md->effects[e2].value - tcore->wards[4];
                                        }
                                        turns = md->duration;
                                        if (tcore->ailment != 0xFF && tcore->ailment != 4) {
                                            dmg = 0;
                                        }
                                        break;
                                    } else if (md->effects[e2].type == 0xA) {
                                        ail = 2;
                                        if (Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                            dmg = 0;
                                        } else {
                                            dmg = md->effects[e2].value - tcore->wards[2];
                                        }
                                        turns = md->duration;
                                        break;
                                    }
                                }
                                if (Battle_Roll(dmg, 1000) == TRUE) {
                                    hit->ailment = ail;
                                    hit->ailmentTurns = func_ov02_0224BC48(battle, cmd->unit, turns);
                                    if (ail == 0) {
                                        hit->unk8 = -(tcore->maxHp * 10 / 100);
                                        if (hit->unk8 == 0) {
                                            hit->unk8 = -1;
                                        }
                                    }
                                    func_ov02_0224BED8(tcore, hit);
                                    if (hitIdx < 11 && res->hits[n][hitIdx].id != -1) {
                                        hitIdx++;
                                    }
                                    hit = &res->hits[n][hitIdx];
                                }
                            }
                            if (tcore->ailment == 0xFF && hit->ailment == 0xFF) {
                                s32 c;
                                if (Battle_UnitHasTrait(battle, tIdx, 0x21) == TRUE ||
                                    Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                    c = 0;
                                } else {
                                    c = md->unk17 - tcore->wards[5];
                                }
                                if (Battle_Roll(c, 100) == TRUE) {
                                    for (i = 0; i < 200; i++) {
                                        if (tIdx == battle->turns[i].unit) {
                                            hit->ailment = 5;
                                            break;
                                        }
                                    }
                                    func_ov02_0224BED8(tcore, hit);
                                    if (hitIdx < 11 && res->hits[n][hitIdx].id != -1) {
                                        hitIdx++;
                                    }
                                    hit = &res->hits[n][hitIdx];
                                }
                            }
                        }
                    } else {
                        hit->result = 2;
                        hit->hpDelta = 0;
                        hit->mpDelta = 0;
                        hit->unkE = 0;
                        hit->ailment = 0xFF;
                        hit->cured = 0xFF;
                    }
                    func_ov02_0224BED8(tcore, hit);
                    if (hitIdx < 10) {
                        hitIdx++;
                    }
                }
                if (hitIdx != 0) {
                    res->masks[n] = cmd->targets[t];
                    n++;
                }
            }
        } else {
            /* ---- support / status moves ---- */
            aSpi = unit->core.stats[2][0] + unit->core.stats[2][1] + unit->core.stats[2][2];
            if (isEnemy == 0) {
                if (cmd->targets[0] & 0x40) {
                    count = 3;
                } else {
                    count = 6;
                }
            } else {
                if (cmd->targets[0] & 0x40) {
                    count = 6;
                } else {
                    count = 3;
                }
            }
            hitIdx = 0;
            res->masks[0] = cmd->targets[0];
            for (t = 0; t < count; t++) {
                s32 tIdx;
                BattleUnit *target;
                BOOL ok;
                BattleHit *hit;
                s32 e;

                if (count == 3) {
                    tIdx = battle->formation[0][t];
                } else {
                    tIdx = battle->formation[1][t];
                }
                if (tIdx == -1) {
                    continue;
                }
                target = &battle->units[tIdx];
                if (target->unk0 == -1) {
                    continue;
                }
                if (!(cmd->targets[0] & target->unk1)) {
                    continue;
                }
                ok = FALSE;
                if (md->effects[0].type != 0x12) {
                    if (target->core.hp > 0 || target->core.maxHp < 0) {
                        ok = TRUE;
                    }
                } else {
                    if (target->core.ailment == 2) {
                        ok = TRUE;
                    }
                }
                if (!ok) {
                    continue;
                }
                hit = &res->hits[0][hitIdx];
                hit->id = target->unk0;
                hit->hpDelta = 0;
                hit->mpDelta = 0;
                hit->unkE = 0;
                hit->cured = 0xFF;
                tSpi = target->core.stats[2][0] + target->core.stats[2][1] + target->core.stats[2][2];
                for (e = 0; e < 2; e++) {
                    u8 type = md->effects[e].type;
                    if ((type >= 4 && type <= 9) || (type >= 0x15 && type <= 0x1C) || type == 0xF) {
                        if (type == 5) {
                            if (md->effects[e].value > 0) {
                                hit->buff = 0;
                            } else {
                                hit->buff = 1;
                            }
                            stat = target->core.stats[0][0];
                        } else if (type == 6) {
                            if (md->effects[e].value > 0) {
                                hit->buff = 2;
                            } else {
                                hit->buff = 3;
                            }
                            stat = target->core.stats[1][0];
                        } else if (type == 7) {
                            if (md->effects[e].value > 0) {
                                hit->buff = 4;
                            } else {
                                hit->buff = 5;
                            }
                            stat = target->core.stats[2][0];
                        } else if (type == 8) {
                            if (md->effects[e].value > 0) {
                                hit->buff = 6;
                            } else {
                                hit->buff = 7;
                            }
                            stat = target->core.stats[3][0];
                        } else if (type == 0xF) {
                            if (md->effects[e].value > 0) {
                                hit->buff = 0x18;
                            } else {
                                hit->buff = 0x19;
                            }
                        } else if (type >= 0x15 && type <= 0x1C) {
                            if (md->effects[e].value > 0) {
                                switch (type) {
                                case 0x15:
                                    hit->buff = 0xA;
                                    break;
                                case 0x16:
                                    hit->buff = 0xE;
                                    break;
                                case 0x17:
                                    hit->buff = 0x12;
                                    break;
                                case 0x18:
                                    hit->buff = 0x14;
                                    break;
                                case 0x19:
                                    hit->buff = 8;
                                    break;
                                case 0x1A:
                                    hit->buff = 0x16;
                                    break;
                                case 0x1B:
                                    hit->buff = 0xC;
                                    break;
                                case 0x1C:
                                    hit->buff = 0x10;
                                    break;
                                }
                            } else {
                                switch (type) {
                                case 0x15:
                                    hit->buff = 0xB;
                                    break;
                                case 0x16:
                                    hit->buff = 0xF;
                                    break;
                                case 0x17:
                                    hit->buff = 0x13;
                                    break;
                                case 0x18:
                                    hit->buff = 0x15;
                                    break;
                                case 0x19:
                                    hit->buff = 9;
                                    break;
                                case 0x1A:
                                    hit->buff = 0x17;
                                    break;
                                case 0x1B:
                                    hit->buff = 0xD;
                                    break;
                                case 0x1C:
                                    hit->buff = 0x11;
                                    break;
                                }
                            }
                        } else if (type == 9) {
                            hit->buff = 0x1A;
                        }
                        if (cmd->targets[0] & 0x40) {
                            achance = 101;
                        } else {
                            achance = (aSpi + unit->core.level * 5) * 101 / (tSpi + target->core.level * 5);
                        }
                        if (Battle_Roll(achance, 100) == TRUE) {
                            hit->buffValue = md->effects[e].isPercent != 0 ? stat * md->effects[e].value / 100 : md->effects[e].value;
                            hit->buffTurns = md->duration;
                            hit->result = 5;
                        } else {
                            hit->result = 6;
                        }
                    } else if (type >= 0xA && type <= 0xE) {
                        immune = FALSE;
                        if (type == 0xD) {
                            ail = 3;
                            if (Battle_UnitHasTrait(battle, tIdx, 0x1E) == TRUE ||
                                Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                dmg = 0;
                                immune = TRUE;
                            } else {
                                dmg = target->core.wards[3];
                            }
                            if (target->core.ailment != 0xFF && target->core.ailment != 3) {
                                dmg = 0;
                                immune = TRUE;
                            }
                        } else if (type == 0xB) {
                            ail = 1;
                            if (Battle_UnitHasTrait(battle, tIdx, 0x1F) == TRUE ||
                                Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                dmg = 0;
                                immune = TRUE;
                            } else {
                                dmg = target->core.wards[1];
                            }
                            if (target->core.ailment != 0xFF && target->core.ailment != 1) {
                                dmg = 0;
                                immune = TRUE;
                            }
                        } else if (type == 0xC) {
                            ail = 0;
                            if (Battle_UnitHasTrait(battle, tIdx, 0x1D) == TRUE ||
                                Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                dmg = 0;
                                immune = TRUE;
                            } else {
                                dmg = target->core.wards[0];
                            }
                        } else if (type == 0xE) {
                            ail = 4;
                            if (Battle_UnitHasTrait(battle, tIdx, 0x20) == TRUE ||
                                Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                dmg = 0;
                                immune = TRUE;
                            } else {
                                dmg = target->core.wards[4];
                            }
                            if (target->core.ailment != 0xFF && target->core.ailment != 4) {
                                dmg = 0;
                                immune = TRUE;
                            }
                        } else if (type == 0xA) {
                            ail = 2;
                            if (Battle_UnitHasTrait(battle, tIdx, 0x31) == TRUE) {
                                dmg = 0;
                                immune = TRUE;
                            } else {
                                dmg = target->core.wards[2];
                            }
                        }
                        if (cmd->targets[0] & 0x40) {
                            achance = 101;
                        } else if (immune) {
                            achance = 0;
                        } else {
                            achance = (aSpi + unit->core.level * 5) * 100 / (tSpi + target->core.level * 5 + dmg);
                        }
                        if (Battle_Roll(achance, 100) == TRUE && Battle_RollEff(md, e, 1000) == TRUE) {
                            hit->ailment = ail;
                            hit->ailmentTurns = func_ov02_0224BC48(battle, cmd->unit, md->duration);
                            hit->result = 5;
                            if (ail == 0) {
                                hit->unk8 = -(target->core.maxHp * 10 / 100);
                                if (hit->unk8 == 0) {
                                    hit->unk8 = -1;
                                }
                            } else if (ail == 2) {
                                hit->hpDelta = -target->core.hp;
                            }
                        } else {
                            hit->result = 6;
                        }
                    } else if (type == 0x10) {
                        s16 v;
                        func_ov02_0224BD28(&unit->core, &partyA);
                        func_ov02_0224BD28(&target->core, &partyT);
                        if (unit->core.maxMp > 0) {
                            partyA.mp += Battle_MpCostAfterTraits(battle, cmd->unit, md->mpCost);
                        }
                        v = sub_0205498c(cmd->move, &partyA, &partyT);
                        if (target->core.ailment == 2) {
                            hit->result = 4;
                        } else {
                            hit->result = 3;
                            hit->hpDelta = v;
                        }
                    } else if (type == 0x11) {
                        s16 v;
                        func_ov02_0224BD28(&unit->core, &partyA);
                        func_ov02_0224BD28(&target->core, &partyT);
                        if (unit->core.maxMp > 0) {
                            partyA.mp += Battle_MpCostAfterTraits(battle, cmd->unit, md->mpCost);
                        }
                        v = sub_0205498c(cmd->move, &partyA, &partyT);
                        if (target->core.ailment == 2) {
                            hit->result = 4;
                        } else {
                            hit->result = 3;
                            hit->mpDelta = md->mpCost;
                            hit->unkE = v;
                        }
                    } else if (type == 0x12) {
                        if (target->core.ailment != 2) {
                            hit->result = 4;
                        } else {
                            hit->cured = 2;
                            hit->result = 3;
                            target->core.ailment = 0xFF;
                        }
                    } else if (type == 0x13) {
                        if (target->core.ailment != 0) {
                            hit->result = 4;
                        } else {
                            hit->cured = 0;
                            hit->result = 3;
                        }
                    } else if (type == 0x14) {
                        if (target->core.ailment != 0xFF && target->core.ailment != 2) {
                            hit->cured = target->core.ailment;
                            hit->result = 3;
                        } else if (hit->result == 0xFF) {
                            hit->result = 4;
                        }
                    }
                }
                func_ov02_0224BED8(&target->core, hit);
                hitIdx++;
            }
        }
    } else {
        /* ---- items ---- */
        BattleUnit *target;
        u16 item;
        s32 fl;
        BattleHit *hit;
        u8 a;
        item = move & ~0x8000;
        row = res->hits[0];
        for (t = 0; t < 5; t++, row += 12) {
            s32 jj;
            u8 hitIdx;
            if (cmd->targets[t] == 0) {
                break;
            }
            hitIdx = 0;
            res->masks[t] = cmd->targets[t];
            for (jj = 0; jj < 3; jj++) {
                s32 tIdx = battle->formation[0][jj];

                if (tIdx == -1) {
                    continue;
                }
                target = &battle->units[tIdx];
                if (!(target->unk1 & cmd->targets[t])) {
                    continue;
                }
                hit = &row[hitIdx];
                hit->id = target->unk0;
                hit->hpDelta = 0;
                hit->mpDelta = 0;
                hit->unkE = 0;
                hit->cured = 0xFF;
                func_ov02_0224BD28(&target->core, &partyA);
                if (sub_02054b04(item, &partyA) == TRUE) {
                    fl = sub_02054d10(item);
                    if (fl & 2) {
                        hit->mpDelta = sub_02054da8(item, target->core.maxMp);
                        partyA.mp = target->core.mp;
                    }
                    if ((fl & 1) || (fl & 8)) {
                        hit->hpDelta = sub_02054da8(item, target->core.maxHp);
                        partyA.hp = target->core.hp;
                    }
                    a = target->core.ailment;
                    func_ov02_0224BDE4(&target->core, &partyA);
                    if (a != 0xFF && partyA.unk118 == 0xFFFF) {
                        hit->cured = a;
                    }
                    if ((fl & 4) && a == 2) {
                        hit->cured = 2;
                    }
                    hit->result = 3;
                } else {
                    hit->result = 4;
                }
                func_ov02_0224BED8(&target->core, hit);
                hitIdx++;
            }
        }
        func_ov02_0224BE38(battle, item);
    }
}

/* 0x0224B470 */
/* 0x0224B470: add `delta` to a unit's HP; at 0 HP the ailment byte is set to 2. Clamped to maxHp.
   Same enemy redirection as 0x0224B520. Returns the new HP. */
s32 func_ov02_0224B470(Battle *battle, s8 idx, s32 delta) {
    BattleUnit *unit = &battle->units[idx];
    UnitCore *core = &unit->core;
    if (idx >= 6 && battle->unk5755 == 1) {
        s32 i;
        BattleUnit *p;
        p = &battle->units[6];
        for (i = 6; i <= 11; i++, p++) {
            if (p->unk0 != -1 && p->core.species == sub_02055d18(core->species)) {
                break;
            }
        }
        core = &p->core;
    }
    core->hp += delta;
    if (core->hp <= 0) {
        core->hp = 0;
        core->ailment = 2;
    }
    if (core->maxHp < core->hp) {
        core->hp = core->maxHp;
    }
    return core->hp;
}

/* 0x0224B520 */
/* 0x0224B520: add `delta` to a unit's MP if it is above 0, clamped to [0, maxMp]; returns the new MP.
   For an enemy while battle+0x5755 == 1 the change goes to the first enemy whose species matches
   sub_02055d18(species). */
s32 func_ov02_0224B520(Battle *battle, s8 idx, s32 delta) {
    BattleUnit *unit = &battle->units[idx];
    UnitCore *core = &unit->core;
    if (idx >= 6 && battle->unk5755 == 1) {
        s32 i;
        BattleUnit *p;
        p = &battle->units[6];
        for (i = 6; i <= 11; i++, p++) {
            if (p->unk0 != -1 && p->core.species == sub_02055d18(core->species)) {
                break;
            }
        }
        core = &p->core;
    }
    if (core->mp > 0) {
        core->mp += delta;
        if (core->mp < 0) {
            core->mp = 0;
        }
        if (core->maxMp < core->mp) {
            core->mp = core->maxMp;
        }
    }
    return core->mp;
}

/* 0x0224B5C8 */
/* 0x0224B5C8: adds every defeated enemy's EXP x (100 + best LuckyMedal in the party) / 100 to battle->expGain
   and returns the total. */
s32 Battle_ComputeExpReward(Battle *battle) {
    s32 i;
    s32 best = 0;
    BattleUnit *unit;
    s32 mult = 100;
    s32 s;
    s32 total;
    unit = battle->units;
    for (i = 0; i <= 5; i++, unit++) {
        if (unit->unk0 != -1) {
            s16 v = sub_0205556c(0, unit->unk4);
            if (best < v) {
                best = v;
            }
        }
    }
    mult += best;
    unit = &battle->units[6];
    for (i = 0; i < 6; i++, unit++) {
        if (unit->unk0 != -1 && unit->core.hp <= 0) {
            EnemyData *data = sub_02032c38(unit->core.species);
            for (s = 0; s < 8; s++) {
                battle->expGain[s] += data->exp[s] * mult / 100;
            }
        }
    }
    total = 0;
    for (s = 0; s < 8; s++) {
        total += battle->expGain[s];
    }
    return total;
}

/* 0x0224B6D4 */
void func_ov02_0224B6D4(Battle *b) {
    u32 i;
    u32 j;
    u32 id;
    s32 u;
    s32 rate;
    s32 maxv;
    u32 v;
    u16 sum;
    u16 a;
    s32 amount;
    DropEntry0224B6D4 *tbl;
    u16 rnd;
    u32 e;
    s32 found;
    s16 val;
    u8 n;
    BattleUnit *p;
    u32 k;

    n = 0;
    for (i = 0; i < 3; i++) {
        b->unk713E[i] = 0xFFFF;
    }
    found = 0;
    for (j = 0; j < 5; j++) {
        id = data_ov02_0216C5C4[j];
        if ((u16)id >= 0x1F6 && id != -1) {
            found++;
            sub_0205428c(id, &a, &amount);
            if (a != 0xFFFF) {
                b->unk713E[0] = a;
            }
            b->unk713C += (s16)amount;
        }
    }
    if (found != 0) {
        return;
    }
    for (k = 0; k < 5; k++) {
        id = sub_02056c2c(k);
        if (id != 0xFFFF) {
            tbl = sub_020ce888(id);
            v = sub_02056c54(k);
            if (v != 0xFFFF && BattleRand(0xD2) >= 0xC9) {
                b->unk713E[n] = v;
                n++;
            } else {
                rnd = BattleRand(200);
                sum = 0;
                e = 0;
                do {
                    val = tbl[e].val;
                    if (val >= 0) {
                        if (n < 3) {
                            sum += tbl[e].weight;
                            if (rnd < sum) {
                                b->unk713E[n] = val;
                                n++;
                                break;
                            }
                        }
                    } else {
                        sum += tbl[e].weight;
                        if (rnd < sum) {
                            b->unk713C += (s16)-val;
                            break;
                        }
                    }
                    e++;
                } while (e < 8);
            }
        }
    }
    maxv = 0;
    rate = 100;
    u = 0;
    p = &b->units[0];
    do {
        if (p->unk0 != -1) {
            s16 r = sub_0205551c(0, p->unk4);
            if (maxv < r) {
                maxv = r;
            }
        }
        u++;
        p++;
    } while (u <= 5);
    rate += maxv;
    if (rate > 100) {
        b->unk713C = b->unk713C * rate / 100;
    }
}

/* 0x0224B93C */
/* 0x0224B93C: scan rate per enemy = 15 - (stage - tamerRank) * 5 * (100 + best Magnifier) / 100, min 1. */
void Battle_ComputeScanRates(Battle *battle) {
    s32 i;
    s32 j;
    s16 sum;
    s32 best;
    BattleUnit *unit;
    DigimonData *party;
    s32 mult;
    s32 rank;
    for (i = 0; i < 5; i++) {
        battle->scanRate[i] = 0;
        battle->scanId[i] = 0xFFFF;
    }
    if (sub_02054844() == 0) {
        return;
    }
    best = 0;
    mult = 100;
    unit = battle->units;
    for (i = 0; i <= 5; i++, unit++) {
        if (unit->unk0 != -1) {
            party = sub_02032ae4(unit->unk4);
            sum = 0;
            for (j = 0; j < 4; j++) {
                if (party->skill[j] != -1) {
                    TraitData0224B93C *t = sub_02032e70(party->skill[j]);
                    if (t->type == 0x2E) {
                        if (t->stack == 0) {
                            if (sum < t->value) {
                                sum = t->value;
                            }
                        } else {
                            sum += t->value;
                        }
                    }
                }
            }
            if (best < sum) {
                best = sum;
            }
        }
    }
    mult += best;
    rank = sub_02033258();
    unit = &battle->units[6];
    for (i = 0; i < 6; i++, unit++) {
        if (unit->unk0 != -1) {
            s32 rate;
            battle->scanId[i] = unit->unk4;
            rate = 15 - (sub_02030714(unit->unk4) - rank) * 5 * mult / 100;
            if (rate <= 0) {
                rate = 1;
            }
            battle->scanRate[i] = rate;
        }
    }
}

/* 0x0224BAC8 */
/* 0x0224BAC8: escape check. Average SPD (base+mod1) of living enemies vs the escaper's SPD;
   success if BattleRand(106) < Flee + (avg < mine ? 75 : 50). */
BOOL Battle_TryEscape(Battle *battle, s32 idx) {
    u8 count;
    u16 spd;
    s32 i;
    BattleUnit *unit;
    u16 mine;
    s32 flee;
    count = 0;
    spd = 0;
    unit = &battle->units[6];
    for (i = 6; i <= 11; i++, unit++) {
        if (unit->unk0 != -1 && unit->core.hp > 0) {
            count++;
            spd += unit->core.stats[3][0] + unit->core.stats[3][1];
        }
    }
    spd /= count;
    unit = &battle->units[idx];
    mine = unit->core.stats[3][0] + unit->core.stats[3][1] + unit->core.stats[3][2];
    flee = sub_0205547c(0, unit->unk4);
    if (spd < mine) {
        if (BattleRand(106) < flee + 75) {
            return TRUE;
        }
    } else {
        if (BattleRand(106) < flee + 50) {
            return TRUE;
        }
    }
    return FALSE;
}

/* 0x0224BBB8 */
/* 0x0224BBB8: TRUE if any of the unit's 4 traits has effect type `type`. */
BOOL Battle_UnitHasTrait(Battle *battle, s32 idx, s32 type) {
    s32 i;
    for (i = 0; i < 4; i++) {
        s16 trait = battle->units[idx].core.traits[i];
        if (trait != -1 && type == sub_02054df8(trait)) {
            return TRUE;
        }
    }
    return FALSE;
}

/* 0x0224BC0C */
/* 0x0224BC0C: MP cost reduced by trait 0x1B, floored at 0. */
s16 Battle_MpCostAfterTraits(Battle *battle, s32 idx, s16 cost) {
    cost = (s16)(cost - sub_02054ef0(0x1B, cost, battle->units[idx].core.traits));
    if (cost < 0) {
        cost = 0;
    }
    return cost;
}

/* 0x0224BC48 */
u8 func_ov02_0224BC48(Battle *battle, s32 idx, u8 value) {
    return value + sub_02054ef0(0x1C, value, battle->units[idx].core.traits);
}

/* 0x0224BC78 */
/* 0x0224BC78: damage reduction from the element's Aura trait (0x24-0x2A) plus trait 0x2B. */
s32 Battle_ElementTraitReduction(Battle *battle, s32 idx, s32 element, s32 dmg) {
    u8 type;
    switch (element) {
    case 1:
        type = 0x24;
        break;
    case 0:
        type = 0x25;
        break;
    case 5:
        type = 0x26;
        break;
    case 2:
        type = 0x27;
        break;
    case 7:
        type = 0x28;
        break;
    case 6:
        type = 0x29;
        break;
    case 4:
        type = 0x2A;
        break;
    default:
        return 0;
    }
    return sub_02054ef0(type, dmg, battle->units[idx].core.traits) +
           sub_02054ef0(0x2B, dmg, battle->units[idx].core.traits);
}

/* 0x0224BD28 */
/* 0x0224BD28: write a battle unit's state back to its party record (inverse of 0x0224BDE4). */
void func_ov02_0224BD28(UnitCore *core, DigimonData *party) {
    s32 i;
    party->hp = core->hp;
    party->hpMax = core->maxHp;
    party->mp = core->mp;
    party->mpMax = core->maxMp;
    party->stat[0] = core->stats[0][0] + core->stats[0][1] + core->stats[0][2];
    party->stat[1] = core->stats[1][0] + core->stats[1][1] + core->stats[1][2];
    party->stat[2] = core->stats[2][0] + core->stats[2][1] + core->stats[2][2];
    party->stat[3] = core->stats[3][0] + core->stats[3][1] + core->stats[3][2];
    party->unk118 = core->ailment == 0xFF ? 0xFFFF : core->ailment;
    for (i = 0; i < 4; i++) {
        party->skill[i] = core->traits[i];
    }
}

/* 0x0224BDE4 */
void func_ov02_0224BDE4(UnitCore *dst, DigimonData *src) {
    dst->hp = src->hp;
    dst->maxHp = src->hpMax;
    dst->mp = src->mp;
    dst->maxMp = src->mpMax;
    if (src->unk118 != 0xFFFF) {
        dst->ailment = src->unk118;
    } else {
        dst->ailment = 0xFF;
        dst->ailmentTurns = 0;
        dst->unk5A = 0;
    }
}

/* 0x0224BE38 */
/* 0x0224BE38: decrement counter `id`; when it hits 0, remove it and shift the rest down. */
void func_ov02_0224BE38(Battle *battle, u16 id) {
    s32 i;
    BattleCounter *p = battle->counters;
    BattleCounter *next;
    for (i = 0; i < 0x39; i++, p++) {
        if (p->id == id) {
            if (--p->count != 0) {
                return;
            }
            next = p + 1;
            for (; i < 0x38; i++, p++, next++) {
                if (next->id == 0xFFFF) {
                    break;
                }
                p->id = next->id;
                p->count = next->count;
            }
            for (; i < 0x39; i++, p++) {
                p->id = 0xFFFF;
            }
            return;
        }
    }
}

/* 0x0224BED8 */
void func_ov02_0224BED8(UnitCore *core, BattleHit *e) {
    s32 n;
    Battle *battle;
    s32 sp;
    s32 i;
    s32 j;
    MoveData *m;

    if (sub_02055ca0(core->species) >= 2) {
        battle = func_ov02_02228C70();
        sp = sub_02055d18(core->species);
        i = 6;
        do {
            if (sp == battle->units[i].core.species) {
                core = &battle->units[i].core;
                n = 5;
                break;
            }
            i++;
        } while (i < 12);
    } else {
        n = 1;
    }
    if (data_ov02_0225ED04[2] != 0 && data_ov02_0225ED04[3] == 0 && data_ov02_0225ED04[0] <= 0) {
        e->hpDelta = 0;
    }
    core->hp = core->hp + e->hpDelta;
    if (core->hp < 0) {
        core->hp = 0;
        core->ailment = 2;
        core->ailmentTurns = 0;
        core->unk5A = 0;
        if (!(core->flags & 1)) {
            if (core->friendship >= 5) {
                core->friendship -= 5;
            } else {
                core->friendship = 0;
            }
            core->flags |= 1;
        }
    } else if (core->maxHp < core->hp) {
        core->hp = core->maxHp;
    }
    if (core->maxMp > 0) {
        if (e->unkE != 0) {
            core->mp = core->mp + e->unkE;
        } else {
            core->mp = core->mp + e->mpDelta;
        }
        if (core->mp < 0) {
            core->mp = 0;
        } else if (core->maxMp < core->mp) {
            core->mp = core->maxMp;
        }
        for (i = 0; i < 7; i++) {
            if (core->moves[i].id != -1) {
                m = sub_02032e4c(core->moves[i].id);
                if (m->mpCost <= core->mp) {
                    core->moves[i].noMp = 0;
                } else {
                    core->moves[i].noMp = 1;
                }
            }
        }
    }
    if (e->cured != 0xFF) {
        core->ailment = 0xFF;
        core->ailmentTurns = 0;
        core->unk5A = 0;
    }
    if (e->ailment != 0xFF && core->ailment != e->ailment) {
        core->ailment = e->ailment;
        core->ailmentTurns = e->ailmentTurns;
        if (e->ailment == 0) {
            core->unk5A = e->unk8;
        } else if (e->ailment == 5) {
            core->counter = core->counter + core->wait;
        }
    }
    j = 0;
    if (n > 0) do {
        if (n == 5) {
            if (battle->units[j + 6].unk0 == -1) {
                continue;
            }
            core = &battle->units[j + 6].core;
        }
        if (e->buff == 0xFF) {
            continue;
        }
        switch (e->buff) {
        case 0:
        case 1:
            core->stats[0][1] = e->buffValue;
            break;
        case 2:
        case 3:
            core->stats[1][1] = e->buffValue;
            break;
        case 4:
        case 5:
            core->stats[2][1] = e->buffValue;
            break;
        case 6:
        case 7:
            core->stats[3][1] = e->buffValue;
            break;
        case 8:
        case 9:
            core->stats[7][1] = e->buffValue;
            break;
        case 10:
        case 11:
            core->stats[6][1] = e->buffValue;
            break;
        case 12:
        case 13:
            core->stats[11][1] = e->buffValue;
            break;
        case 14:
        case 15:
            core->stats[8][1] = e->buffValue;
            break;
        case 16:
        case 17:
            core->stats[13][1] = e->buffValue;
            break;
        case 18:
        case 19:
            core->stats[12][1] = e->buffValue;
            break;
        case 20:
        case 21:
            core->stats[10][1] = e->buffValue;
            break;
        case 24:
        case 25:
            for (j = 7; j <= 10; j++) {
                core->stats[j][1] = e->buffValue;
            }
            break;
        }
        core->buff = e->buff;
        core->buffTurns = e->buffTurns;
        core->buffValue = e->buffValue;
    } while (++j < n);
    data_ov02_0225ED04[0] = data_ov02_0225ED04[0] - data_ov02_0225ED04[1];
    data_ov02_0225ED04[3] = data_ov02_0225ED04[3] + 1;
}
