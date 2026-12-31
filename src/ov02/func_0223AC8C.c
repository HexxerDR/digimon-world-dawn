#include "types.h"
#include "ov02_a.h"

/* 0x0223AC8C: step both fade slots; TRUE once they are idle. The final check never advances slot, so it
   tests slot 0 twice (original bug; the ROM loads the byte once and loops on the register). */
BOOL func_ov02_0223AC8C(void) {
    s32 i;
    s16 level;
    FadeSlot *slot = g_Battle->fades;
    for (i = 0; i < 2; i++) {
        GfxObj *obj = func_0204FBDC(slot->id);
        GfxInfo *info = func_0204F4FC(obj->infoId);
        if (info->data == NULL) {
            slot++;
            continue;
        }
        func_0204ADD4(obj->unk2A, obj->unk2C, obj->x, obj->y, 0x20, info->data + 0xC, obj->unk20, 0,
                      info->unk6 | (info->unkA << 12));
        slot->count--;
        if (slot->mode == 1) {
            level = (10 - slot->count) * 10;
        } else if (slot->mode == 2) {
            level = slot->count * 10;
        }
        func_0205045C(obj->unk20, obj->x, obj->y, 0, level);
        func_0204FF40(slot->id);
        if (slot->count == 0) {
            slot->mode = 0;
        }
        slot++;
    }
    slot = g_Battle->fades;
    for (i = 0; i < 2; i++) {
        if (slot->mode != 0) {
            return FALSE;
        }
    }
    return TRUE;
}
