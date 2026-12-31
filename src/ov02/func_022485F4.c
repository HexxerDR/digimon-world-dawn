#include "types.h"
#include "ov02_b.h"

/* 0x022485F4: player units with friendship < 33 refuse 25% of turns (returns command 0xFFFD). */
s32 Battle_CheckDisobey(Battle *battle, s32 idx) {
    s32 friendship = battle->units[idx].core.friendship;
    if (idx <= 5 && friendship < 33 && BattleRand(4) == 0) {
        return 0xFFFD;
    }
    return 0;
}
// @sym Battle_CheckDisobey
