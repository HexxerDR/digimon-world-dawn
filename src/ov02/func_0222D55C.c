#include "types.h"
#include "ov02_a.h"

/* 0x0222D55C: like BattleUnit_SetByte1 (0x0222D58C) but for the unit embedded in g_Ov02State */
void BattleUnit0_SetByte1(s8 value) {
    g_Ov02State.unit0.byte1 = value;
    g_Ov02State.unit0.byte6 = 0xFF;
}
