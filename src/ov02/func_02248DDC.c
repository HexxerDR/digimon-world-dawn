#include "types.h"
#include "ov02_c.h"

/* 0x02248DDC: resolve the queued command of unit `idx` into battle->res
   (special commands, items, attack moves with the damage formula, support/status moves). */
static inline BOOL Battle_RollEff(MoveData *m, s32 e, s32 n) {
    return m->effects[e].value > BattleRand(n);
}

static inline BOOL Battle_ElemMatch(u8 elems, u8 bit) {
    return elems & bit;
}

void Battle_ResolveAction(Battle *battle, s8 idx) {
    PartyDigimon partyA;
    PartyDigimon partyT;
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
        s32 flags = func_ov02_02248638(battle, func_02055D18(core->species), 0);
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
            md = GetMoveData(move);
            unit->core.mp -= Battle_MpCostAfterTraits(battle, cmd->unit, md->mpCost);
            core = &unit->core;
            for (i = 0; i < 7; i++) {
                if (core->moves[i].id != -1) {
                    if (GetMoveData(core->moves[i].id)->mpCost <= unit->core.mp) {
                        core->moves[i].disabled = 0;
                    } else {
                        core->moves[i].disabled = 1;
                    }
                }
            }
        }
        md = GetMoveData(cmd->move);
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
                    if (p->unk0 != -1 && p->core.species == func_02055D18(p->core.species)) {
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
                                if (p->unk0 != -1 && p->core.species == func_02055D18(p->core.species)) {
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
                    if (Battle_ElemMatch(GetBaseDigimonData(unit->core.species)->elements, bit3)) {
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
                        if (Battle_ElemMatch(GetBaseDigimonData(unit->core.species)->elements, bit3)) {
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
                        if (Battle_ElemMatch(GetBaseDigimonData(unit->core.species)->elements, bit3)) {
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
                                if (p->unk0 != -1 && p->core.species == func_02055D18(p->core.species)) {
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
                                        stat = *(s16 *)((u8 *)tcore->stats[7] + em1 * 6);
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
                        v = UseRecoveryMove(cmd->move, &partyA, &partyT);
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
                        v = UseRecoveryMove(cmd->move, &partyA, &partyT);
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
                if (func_02054B04(item, &partyA) == TRUE) {
                    fl = func_02054D10(item);
                    if (fl & 2) {
                        hit->mpDelta = func_02054DA8(item, target->core.maxMp);
                        partyA.mp = target->core.mp;
                    }
                    if ((fl & 1) || (fl & 8)) {
                        hit->hpDelta = func_02054DA8(item, target->core.maxHp);
                        partyA.hp = target->core.hp;
                    }
                    a = target->core.ailment;
                    func_ov02_0224BDE4(&target->core, &partyA);
                    if (a != 0xFF && partyA.ailment == 0xFFFF) {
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
