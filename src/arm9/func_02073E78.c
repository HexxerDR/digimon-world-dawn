#include "types.h"

/* 8 slots: ids at +0x00, words at +0x10, x at +0x30, y at +0x40 (same layout as the sister game's slot table). */
typedef struct {
    u16 ids[8];
    s32 w[8];
    s16 x[8];
    s16 y[8];
} Slots_0217EC5C;

extern Slots_0217EC5C g_arm9_0217EC5C;
extern s16 g_02119200[];
extern void func_022292EC(s8, s16, s16);

void func_arm9_02073E78(s32 a, s32 b)
{
    u16 *ids = g_arm9_0217EC5C.ids;
    u16 id = ids[b];
    s32 w = g_arm9_0217EC5C.w[b];
    s16 x = g_arm9_0217EC5C.x[b];
    s16 y = g_arm9_0217EC5C.y[b];

    ids[b] = ids[a];
    g_arm9_0217EC5C.w[b] = g_arm9_0217EC5C.w[a];
    g_arm9_0217EC5C.x[b] = g_arm9_0217EC5C.x[a];
    g_arm9_0217EC5C.y[b] = g_arm9_0217EC5C.y[a];
    ids[a] = id;
    g_arm9_0217EC5C.w[a] = w;
    g_arm9_0217EC5C.x[a] = x;
    g_arm9_0217EC5C.y[a] = y;
    if (ids[a] != -1) {
        func_022292EC((s8)ids[a], g_02119200[a * 2], g_02119200[a * 2 + 1]);
    }
    if (ids[b] != -1) {
        func_022292EC((s8)ids[b], g_02119200[b * 2], g_02119200[b * 2 + 1]);
    }
}
