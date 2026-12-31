#include "types.h"
#include "ov02_a.h"

/* 0x02239C28: same as 0x02239878 but for the record from 0x02032D88; buffers taken before the call */
void func_ov02_02239C28(s32 id) {
    BgRes *dst = &g_Battle->bg[7];
    BgRes *src = &g_Battle->bg[8];
    s32 i;
    MoveData *move = func_02032D88(id);
    s32 mask = move->u10.b.targets & 0x1F;
    for (i = 0; i < 5; i++) {
        if (mask & (0x10 >> i)) {
            if (!((u32)move->u10.word >> 31)) {
                dst->colors[i].a = src->colors[i].a = 0x31F;
                dst->colors[i].b = src->colors[i].b = 0x115F;
            } else {
                dst->colors[i].a = src->colors[i].a = 0x7F46;
                dst->colors[i].b = src->colors[i].b = 0x7D00;
            }
        } else {
            dst->colors[i].a = src->colors[i].a = 0x1CE7;
            dst->colors[i].b = src->colors[i].b = 0x4E73;
        }
    }
}
