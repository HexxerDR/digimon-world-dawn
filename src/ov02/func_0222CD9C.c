#include "types.h"
#include "ov02_a.h"

/* 0x0222CD9C: count down every used pair slot; when one reaches 0, fire it and free the slot */
void Battle_TickPairs(void) {
    s32 i;
    BattlePair *pair = g_Battle->pairs;
    for (i = 0; i < 10; i++) {
        if (pair->a != -1) {
            if (pair->b != 0) {
                pair->b--;
            } else {
                func_0204BFA4(pair->a);
                pair->a = -1;
            }
        }
        pair++;
    }
}
