#include "types.h"
#include "ov02_a.h"

/* 0x02239878: colour the five target slots of a move in both palette buffers. Callee-saved registers
   follow the declaration order of the locals (i, dst, src, mask). */
void func_ov02_02239878(s32 moveId) {
    s32 i;
    MoveData *move;
    BgRes *dst;
    BgRes *src;
    s32 mask;
    move = GetMoveData(moveId);
    mask = move->u10.b.targets & 0x1F;
    dst = &g_Battle->bg[7];
    src = &g_Battle->bg[8];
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
