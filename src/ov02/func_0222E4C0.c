#include "types.h"
#include "ov02_a.h"

typedef struct SlotStat {
    s32 hp;      /* 0x00 */
    s32 mp;      /* 0x04 */
    u8 status;   /* 0x08 */
    u8 unk9[3];
} SlotStat;

extern SlotStat data_02256AD8[];

/* 0x0222E4C0: push a fighter's new HP into its display slot and start the HP/MP bar animations */
void func_ov02_0222E4C0(s8 idx, s32 keepStatus) {
    BattleFighter *f;
    FighterCore *core;
    BattleSlotInfo *info;
    SlotStat *st;
    s32 i;

    info = func_02059750(idx);
    f = &g_Battle->fighters[idx];
    st = &data_02256AD8[idx];
    core = &f->core;

    if (func_02055CA0(core->species) >= 2) {
        s32 sp = func_02055D18(core->species);
        idx = 6;
        f = &g_Battle->fighters[6];
        for (i = 6; i <= 11; i++) {
            if (f->core.species == sp) {
                break;
            }
            f++;
            idx++;
        }
        if (i == 12) {
            return;
        }
        st = &data_02256AD8[idx];
        core = &f->core;
    }
    if (g_Battle->slotInit[idx] == 0) {
        info->unk0 = info->unk2;
        info->unk4 = st->hp;
        g_Battle->slotInit[idx] = 1;
    }
    info->unk2 = st->hp;
    info->unk6 = core->maxHp;
    if (info->unk2 < 0) {
        info->unk2 = 0;
    }
    if (core->maxHp < info->unk2) {
        info->unk2 = core->maxHp;
    }
    info->unkA = info->unk8;
    info->unk8 = st->mp;
    info->unkC = core->maxMp;
    if (keepStatus == 0) {
        info->unk11 = info->unk10;
        info->unk10 = st->status;
        if (info->unk10 == 2) {
            info->unk10 = 0xFF;
        }
    }
    info->level = core->level;
    info->unk14 = f->uid;
    if (info->unk4 == info->unk2) {
        info->hpFrames = 0;
    } else {
        info->hpFrames = 30;
        info->hpPos.v = 0;
        info->hpPos.h.hi = info->unk4;
        info->hpStep.h.hi = info->unk2 - info->unk4;
        info->hpStep.v = info->hpStep.v / info->hpFrames;
    }
    if (info->unkA == info->unk8) {
        info->mpFrames = 0;
    } else {
        info->mpFrames = 30;
        info->mpPos.v = 0;
        info->mpPos.h.hi = info->unkA;
        info->mpStep.h.hi = info->unk8 - info->unkA;
        info->mpStep.v = info->mpStep.v / info->mpFrames;
    }
}
