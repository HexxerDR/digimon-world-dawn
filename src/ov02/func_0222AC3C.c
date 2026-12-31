#include "types.h"
#include "ov02_a.h"

void Battle_ComputeActionWait(s32 reset);   /* ov02 0x0222A8C8 */
void func_ov02_0222AA58(TurnEntry *entry);

/* 0x0222AC3C */
void func_ov02_0222AC3C(BattleTask *task) {
    s32 i;
    u8 idx;
    TurnEntry *entry;
    FighterCore *f;

    idx = task->turnHead + 1;
    if (idx >= 200) {
        idx = 0;
    }
    entry = &g_Battle->turns[idx];
    for (i = 1; i < 200; i++) {
        f = &g_Battle->fighters[entry->fighter].core;
        entry++;
        f->counter -= f->wait;
        idx++;
        if (idx >= 200) {
            idx = 0;
            entry = g_Battle->turns;
        }
    }
    Battle_ComputeActionWait(0);
    idx = task->turnHead + 1;
    if (idx >= 200) {
        idx = 0;
    }
    for (i = 1; i < 200; i++) {
        func_ov02_0222AA58(&g_Battle->turns[idx]);
        idx++;
        if (idx >= 200) {
            idx = 0;
        }
    }
}
