#include "types.h"
#include "ov02_b.h"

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
