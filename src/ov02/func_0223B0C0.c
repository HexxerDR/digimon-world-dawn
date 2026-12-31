#include "types.h"
#include "ov02_a.h"

extern u8 data_02255374[];

void func_ov02_0223B278(BattleFx *fx);

/* 0x0223B0C0: create the effect sprite for every living enemy (fighters 6-11) */
void func_ov02_0223B0C0(void) {
    s32 i;
    u8 n = 0;
    BattleFighter *f = &g_Battle->fighters[6];
    BattleFx *fx = g_Battle->fx;
    for (i = 6; i <= 11; i++) {
        fx->active = 0;
        if (f->slot != -1) {
            if (f->core.hp > 0) {
                BattleSlotInfo *info = func_02059750(f->slot);
                s32 k;
                if (!(GetBattleFlags() & 0x40)) {
                    k = func_02055CA0(info->unk14);
                    if (k == -1) {
                        k = 1;
                    }
                } else {
                    k = 1;
                }
                fx->active = 2;
                fx->id = n;
                fx->kind = data_02255374[k - 1];
                fx->obj.unk0 = 0;
                fx->obj.unk1 = 4;
                fx->obj.unk2 = 0xFFFF;
                fx->obj.unk4 = 1;
                fx->obj.unk5 = 0;
                fx->obj.unk6 = fx->kind;
                fx->obj.unk8 = info->unk4;
                fx->obj.unkC = fx->obj.unk10 = info->unk6;
                fx->obj.unk14 = fx->obj.unk16 = 0;
                func_ov02_0223B278(fx);
                func_02052EC8(&fx->obj);
                func_0205353C(&fx->obj);
                func_02058B9C(0x24, fx->obj.x, fx->obj.y, 2, 0, fx->id + 0x2C);
                func_02058EB8(fx->id + 0x2C);
            }
            n++;
        }
        f++;
        fx++;
    }
}
