#include "types.h"
#include "ov02_b.h"

BOOL AI_RollCheck(s32 a, s32 n1, s32 b, s32 n2);

static inline BOOL IsFainted(const BattleUnit *unit)
{
    return unit->core.hp <= 0;
}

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
        range = ((u8 *)GetMoveData(move))[0x13] & 0x1f;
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
                if (Rand(0xdb) + 1 <= 0xb1) {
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
                    range = list[Rand(cnt)];
                }
            }
        }
        cmd = &battle->cmd3EB8;
        cmd->unit = idx;
        cmd->unk6 = move;
        cmd->unk1[0] = range | 0x40;
        cmd->unk1[1] = cmd->unk1[2] = cmd->unk1[3] = cmd->unk1[4] = 0;
        return 1;
    }
    return 0;
}