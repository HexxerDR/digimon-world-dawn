#include "types.h"
#include "ov02_b.h"

/* 0x0224BD28: write a battle unit's state back to its party record (inverse of 0x0224BDE4). */
void func_ov02_0224BD28(UnitCore *core, PartyDigimon *party) {
    s32 i;
    party->hp = core->hp;
    party->maxHp = core->maxHp;
    party->mp = core->mp;
    party->maxMp = core->maxMp;
    party->atk = core->stats[0][0] + core->stats[0][1] + core->stats[0][2];
    party->def = core->stats[1][0] + core->stats[1][1] + core->stats[1][2];
    party->spi = core->stats[2][0] + core->stats[2][1] + core->stats[2][2];
    party->spd = core->stats[3][0] + core->stats[3][1] + core->stats[3][2];
    party->ailment = core->ailment == 0xFF ? 0xFFFF : core->ailment;
    for (i = 0; i < 4; i++) {
        party->traits[i] = core->traits[i];
    }
}
