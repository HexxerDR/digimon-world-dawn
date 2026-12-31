#include "types.h"
#include "ov02_a.h"

static inline BOOL IsLocalBattle(void) {
    return (GetBattleFlags() & 0x40) ? FALSE : TRUE;
}

/* 0x02231964: battle-start step that fills the 30-entry battle RNG table (and syncs it in link battles) */
void Battle_SeedRandTable(BattleTask *task) {
    s32 i;
    switch (task->unk1D) {
    case 0:
        g_Battle->randIdx = 0;
        if (IsLocalBattle() || g_Battle->linkChild == 0) {
            for (i = 0; i < 30; i++) {
                g_Battle->randTbl[i] = Rand(0xFFFF);
            }
        }
        if (IsLocalBattle()) {
            task->unk1C = 3;
            return;
        }
        if (g_Battle->linkChild == 0) {
            task->unk2A = 1;
            task->unk1D++;
        } else {
            task->unk1D++;
        }
        break;
    case 1:
        if (g_Battle->linkChild == 0) {
            if (task->unk2B == 5) {
                task->unk2A = 0;
                task->unk2B = 0;
                task->unk1C = 3;
            }
        } else {
            if (task->unk2B == 1) {
                task->unk2A = 6;
                task->unk1D++;
            }
        }
        break;
    case 2:
        if (task->unk2A == 0 && func_020D9A90() == 0) {
            task->unk2A = 0;
            task->unk2B = 0;
            task->unk1C = 3;
        }
        break;
    }
}
