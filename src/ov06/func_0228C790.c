#include "types.h"
#include "ov06_s.h"
typedef struct { s32 id; u8 pad[0x160]; } Elem0228C790;
typedef struct { u8 pad0[0x48]; Elem0228C790 *elems; s32 *ids; } Obj0228C790;
Elem0228C790 *func_ov06_0228C790(Obj0228C790 *o, s32 idx)
{
s32 i;
s32 id;
Elem0228C790 *p;
Elem0228C790 *e;
    id = o->ids[idx];
    if (id == 0) { return NULL; }
    e = o->elems;
    if (e == NULL) { return NULL; }
    p = e;
    for (i = 0; i < 0x28; i++) {
        if (id == p->id) { return &e[i]; }
        p++;
    }
    return NULL;
}
