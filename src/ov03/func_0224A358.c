#include "types.h"

typedef struct Ov03Ent {
    u8 pad0[4];
    u16 w;
    u8 pad1[2];
} Ov03Ent;

typedef struct Ov03Obj {
    u8 pad0[8];
    Ov03Ent *ents;
    u8 count;
} Ov03Obj;

void func_ov03_0224A358(Ov03Obj *o, s32 idx, s32 val)
{
    Ov03Ent *ents;
    s32 i;
    s32 w;

    ents = o->ents;
    if (idx >= 0) {
        ents[idx].w = (u16)((ents[idx].w & ~0xc00) | (val << 10));
        return;
    }
    for (i = 0; i < o->count; i++) {
        w = ents[i].w;
        w = w & ~0xc00;
        w = w | (val << 10);
        ents[i].w = (u16)w;
    }
}
