#include "types.h"
#include "ov02_c.h"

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
    md = (MoveTargeting *)GetMoveData(move);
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
                    sel = listA[Rand(k)];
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
                    listA[0] = listB[Rand(cnt)];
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
                    if (Rand(0x7C) + 1 <= 0x50) {
                        mode = 1;
                    }
                    if (mode == 0) {
                        if (Rand(0x7C) + 1 <= 0x41) {
                            mode = 2;
                        }
                    }
                    if (mode == 0) {
                        if (Rand(0x7C) + 1 <= 0x50) {
                            mode = 1;
                        }
                    }
                    if (mode == 0) {
                        if (Rand(0x7C) + 1 <= 0x41) {
                            mode = 2;
                        }
                    }
                    if (mode == 0) {
                        listA[0] = AI_PickTargetByRoll(battle, cnt3, listC);
                    } else if (mode == 1) {
                        listA[0] = listA[Rand(best)];
                    } else if (mode == 2) {
                        listA[0] = listB[Rand(k)];
                    }
                } else {
                    listA[0] = listA[Rand(best)];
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
                    sel = listA[Rand(k)];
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
                listA[0] = listB[Rand(best)];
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
            if (Rand(100) & 1) {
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
            if (Rand(100) & 1) {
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
