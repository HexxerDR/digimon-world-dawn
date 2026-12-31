#include "types.h"
#include "ov02_b.h"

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

static inline void SetCmdCA48(BattleCmd *out, s32 idx, u16 move, MoveCA48 *md, u8 sel)
{
    s32 k;

    out->unit = idx;
    out->unk6 = move;
    for (k = 0; k < 5; k++) {
        if (k < md->w.f.nTargets) {
            out->unk1[k] = sel;
        } else {
            out->unk1[k] = 0;
        }
    }
}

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

    out = &battle->cmd3EB8;
    md = GetMoveData(move);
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
                    sel = tmp[Rand(n2)];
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
            if (Rand(100) & 1) {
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
            if (Rand(100) & 1) {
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
