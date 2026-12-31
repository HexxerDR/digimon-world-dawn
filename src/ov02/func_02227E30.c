#include "types.h"
#include "ov02_a.h"

void Battle_StateMachine(void *work);   /* ov02 0x02227EC0 */
extern u8 data_02227E20[];
void func_02053D9C_u8(u8);   /* 0x02053D9C, takes the value it stores */

static inline BOOL IsLinkBattle(void) {
    return (GetBattleFlags() & 0x40) ? TRUE : FALSE;
}

/* 0x02227E30: start the battle task. */
void func_ov02_02227E30(u8 arg) {
    BattleTask *task;
    func_0202DEAC();
    func_0202DF54();
    task = func_02082320(Battle_StateMachine, 0x118);
    task->unk44 = arg;
    task->unk1C = 0;
    task->unk1D = 0;
    g_Ov02State.unk1 = 0;
    if (!IsLinkBattle()) {
        return;
    }
    func_020D9A9C(data_02227E20);
    g_Ov02State.unk4 = 0;
    task->unk2A = 0;
    task->unk2B = 0;
    task->unk2F = 0;
    func_02053D9C_u8(0);
    task->unk2D = 0;
    task->unk2E = 0;
}
