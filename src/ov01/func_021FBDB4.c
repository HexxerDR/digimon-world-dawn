#include "types.h"
#include "ov01_w.h"

void *func_ov01_021FBDB4(u8 *p)
{
    u32 idx;
    u32 acc;
    u8 *base;
    s32 limit;
    limit = *(s16 *)(p + 0x18);
    base = *(u8 **)(p + 0xE8);
    idx = 0;
    acc = 0;
    for (;;) {
        u32 v = *(u16 *)(base + idx * 8);
        if (v == 0xFFFF) {
            return 0;
        }
        acc = (u16)(acc + v);
        if (limit <= (s32)acc) {
            return base + idx * 8;
        }
        idx = (u16)(idx + 1);
    }
}
