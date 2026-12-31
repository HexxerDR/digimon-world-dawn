#include "types.h"
#include "ov02_a.h"

static inline BOOL IsLocalBattle(void) {
    return (GetBattleFlags() & 0x40) ? FALSE : TRUE;
}

/* 0x0222D5AC: unit0 version of 0x0222D690 */
void func_ov02_0222D5AC(s32 keepPos) {
    BattleUnit *unit = &g_Ov02State.unit0;
    BattleSlotInfo *info = func_02059750(g_Ov02State.unit0.byte1);
    u8 v;
    if (keepPos == 0) {
        unit->obj84.unk8 = info->unk4;
        func_0205353C(&unit->obj84);
        if (unit->byte1 <= 5) {
            unit->obj128.unk8 = info->unkA;
            func_0205353C(&unit->obj128);
        }
        unit->flags |= 0x10;
    }
    if (unit->byte1 <= 5) {
        v = GetPartyDigimon(info->unk14)[0x1A];
    } else if (IsLocalBattle()) {
        v = GetEnemyDigimonData(info->unk14)[3];
    } else {
        v = func_02053E6C(info->unk14)[0x1A];
    }
    if (info->unk10 == 0xFF || info->unk10 == 5) {
        func_020590CC(unit->byte6, v);
    } else {
        func_020590CC(unit->byte6, info->unk10 + 9);
    }
}
