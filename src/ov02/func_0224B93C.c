#include "types.h"
#include "ov02_b.h"

typedef struct TraitData0224B93C {
    u16 unk0;
    u16 stack;   /* 0x2: 0 = take the max, else add */
    u8 type;     /* 0x4 */
    u8 pct;      /* 0x5 */
    s16 value;   /* 0x6 */
} TraitData0224B93C;

/* 0x0224B93C: scan rate per enemy = 15 - (stage - tamerRank) * 5 * (100 + best Magnifier) / 100, min 1. */
void Battle_ComputeScanRates(Battle *battle) {
    s32 i;
    s32 j;
    s16 sum;
    s32 best;
    BattleUnit *unit;
    PartyDigimon *party;
    s32 mult;
    s32 rank;
    for (i = 0; i < 5; i++) {
        battle->scanRate[i] = 0;
        battle->scanId[i] = 0xFFFF;
    }
    if (func_02054844() == 0) {
        return;
    }
    best = 0;
    mult = 100;
    unit = battle->units;
    for (i = 0; i <= 5; i++, unit++) {
        if (unit->unk0 != -1) {
            party = GetPartyDigimon(unit->unk4);
            sum = 0;
            for (j = 0; j < 4; j++) {
                if (party->traits[j] != -1) {
                    TraitData0224B93C *t = GetTraitData(party->traits[j]);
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
    rank = GetTamerRank();
    unit = &battle->units[6];
    for (i = 0; i < 6; i++, unit++) {
        if (unit->unk0 != -1) {
            s32 rate;
            battle->scanId[i] = unit->unk4;
            rate = 15 - (GetStage(unit->unk4) - rank) * 5 * mult / 100;
            if (rate <= 0) {
                rate = 1;
            }
            battle->scanRate[i] = rate;
        }
    }
}
// @sym Battle_ComputeScanRates
