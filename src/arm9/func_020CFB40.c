#include "types.h"
#include "arm9_d.h"

typedef struct { s32 v; u8 pad[0x1c]; } Item;

typedef struct {
    u8 active : 1;
    u8 flagB : 1;
    u8 pad[7];
    Item *items;
    s32 count;
    u8 rest[0x28];
} Ent38;

extern u32 func_arm9_02082478(s32);
extern s32 sub_020cc8e4(s32);
extern s32 sub_020d13cc(s32, u16, s16, s16);
extern s32 g_arm9_021F7F80;

s32 func_arm9_020CFB40(s32 idx, s32 start, s32 a, s32 b)
{
    Ent38 *p;
    s32 end;

    if (g_arm9_021F7F80 == 0) return 0;
    if (idx < 0 || idx >= 8) return 0;
    p = (Ent38 *)(*(u8 **)(func_arm9_02082478(g_arm9_021F7F80) + 0x1c) + idx * 0x38);
    if (sub_020cc8e4(p->flagB == 1) == 0) return -1;
    if (start < 0) {
        end = p->count;
        start = 0;
    } else {
        end = start + 1;
    }
    for (; start < end; start++) {
        if (sub_020d13cc(p->flagB != 1, p->items[start].v, a, b) != 0) return start;
    }
    return -1;
}
