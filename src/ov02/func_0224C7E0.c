#include "types.h"
#include "ov02_b.h"

BOOL func_ov02_0224C7E0(Battle *battle, s32 idx) {
    BattleUnit *unit = &battle->units[idx];
    if (unit->core.hp <= unit->core.maxHp / 2) {
        EnemyData *data = func_02032C38(unit->unk4);
        if (Rand(100) < data->fleeChance) {
            BattleCmd *cmd = &battle->cmd3EB8;
            cmd->unit = idx;
            cmd->unk6 = 0xFFFF;
            return TRUE;
        }
    }
    return FALSE;
}
