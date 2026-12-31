#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021F7F80;

typedef struct {
    s32 v;
    u8 pad[0x1c];
} Sub;

typedef struct {
    u8 b0 : 1;
    u8 pad1[7];
    Sub *w8;
    s32 wc;
    u8 pad10[0x28];
} Ent;

typedef struct {
    u8 pad[0x1c];
    Ent *ents;
} Mgr;

s32 func_arm9_020CF91C(s32 a, s32 b)
{
    Ent *e;
    if (g_arm9_021F7F80 == 0) {
        return -1;
    }
    if (a < 0 || a >= 8) {
        return -1;
    }
    e = (Ent *)((u8 *)((Mgr *)func_arm9_02082478())->ents + a * 0x38);
    if (e->b0 == 0) {
        return -1;
    }
    if (b < 0 || b >= e->wc) {
        return -1;
    }
    return e->w8[b].v;
}
