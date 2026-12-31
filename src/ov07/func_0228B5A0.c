#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    u8 pad1[0x34 - 0x20];
    s32 w34;
    u8 pad2[0x3c - 0x38];
    s32 w3c;
} Obj0228B5A0;

extern u16 g_022A43DC[];

s32 sub_0228d218(Obj0228B5A0 *);
s32 sub_0228d30c(Obj0228B5A0 *);
s32 sub_0228d45c(Obj0228B5A0 *);

void func_ov07_0228B5A0(Obj0228B5A0 *o)
{
    u16 loc[4];
    s32 i;
    u16 *lp;

    lp = loc;
    i = 0;
    loc[0] = g_022A43DC[0];
    loc[1] = g_022A43DC[1];
    loc[2] = g_022A43DC[2];
    loc[3] = g_022A43DC[3];
    do {
        ((s32 *)(o->p1c + 0x160))[i] = sub_0207a944(lp[i], 0, 0, 7, 0);
        if (i == 0) {
            if (o->w34 != o->w3c) {
                sub_0207c034(((s32 *)(o->p1c + 0x160))[i], 0, -1);
            } else {
                sub_0207c034(((s32 *)(o->p1c + 0x160))[i], 2, -1);
            }
        }
        if (i == 1) {
            if (sub_0228d218(o) != 0 && sub_0228d30c(o) != 0) {
                sub_0207c034(((s32 *)(o->p1c + 0x160))[i], 0, -1);
            } else {
                sub_0207c034(((s32 *)(o->p1c + 0x160))[i], 2, -1);
            }
        }
        if (i == 2) {
            if (sub_0228d45c(o) != 0) {
                sub_0207c034(((s32 *)(o->p1c + 0x160))[i], 0, -1);
            } else {
                sub_0207c034(((s32 *)(o->p1c + 0x160))[i], 2, -1);
            }
        }
        i++;
    } while (i < 4);
}
