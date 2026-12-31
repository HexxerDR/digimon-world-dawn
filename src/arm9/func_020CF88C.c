#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021F7F80;

typedef struct {
    u8 b0 : 1;
    u8 pad1[0xf];
    s32 w10[8];
    u8 pad30[8];
} Ent;

typedef struct {
    u8 pad[0x1c];
    Ent *ents;
} Mgr;

s32 func_arm9_020CF88C(s32 a, s32 b, s32 c)
{
    Ent *e;
    if (g_arm9_021F7F80 == 0) {
        return 0;
    }
    if (a < 0 || a >= 8) {
        return 0;
    }
    e = (Ent *)((u8 *)((Mgr *)func_arm9_02082478())->ents + a * 0x38);
    if (e->b0 == 0) {
        return 0;
    }
    if (b < 0 || b >= 8) {
        return 0;
    }
    e->w10[b] = c;
    return 1;
}
