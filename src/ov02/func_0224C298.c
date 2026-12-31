#include "types.h"
#include "ov02_b.h"

typedef struct MoveData0224C298 {
    u8 unk0[5];
    u8 kind;   /* 0x05 */
} MoveData0224C298;

/* 0x0224C298: enemy AI turn: special group command 0xFFF8, else a slot-4 special move, else flee at low HP,
   else pick a move slot and dispatch on the move kind. */
void AI_ChooseAction(Battle *battle, s8 idx) {
    BattleUnit *unit = &battle->units[idx];
    EnemyData *data = func_02032C38(unit->unk4);
    s32 slot;
    if (func_ov02_02248638(battle, func_02055D18(unit->unk4), 1)) {
        BattleCmd *cmd = &battle->cmd3EB8;
        cmd->unit = idx;
        cmd->unk6 = 0xFFF8;
        return;
    }
    slot = func_ov02_0224C4EC(data);
    if (slot > 0 && func_ov02_0224C524(battle, idx, data->moves[slot]) == 1) {
        return;
    }
    if (data->unk5C == 1 && func_ov02_0224C7E0(battle, idx) == 1) {
        return;
    }
    slot = func_ov02_0224C85C(battle, idx);
    switch (((MoveData0224C298 *)GetMoveData(data->moves[slot]))->kind) {
    case 0:
        func_ov02_0224CA48(battle, idx, data->moves[slot]);
        break;
    case 1:
        func_ov02_0224CFB0(battle, idx, data->moves[slot]);
        break;
    case 2:
        break;
    }
}
// @sym AI_ChooseAction
