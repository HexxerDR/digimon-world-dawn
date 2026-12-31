#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
} Sel0228B7B4;

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    u8 pad1[0x28 - 0x20];
    Sel0228B7B4 *p28;
    u8 pad2[0x34 - 0x2c];
    s32 w34;
    u8 pad3[0x3c - 0x38];
    s32 w3c;
    u8 pad4[0x50 - 0x40];
    s32 w50;
} Obj0228B7B4;

void sub_0228b9f4(void);
void sub_0202ba14(s16, s32, s32);
void sub_0207c034(s32, s32, s32);
s32 sub_0228d218(Obj0228B7B4 *);
s32 sub_0228d30c(Obj0228B7B4 *);
s32 sub_0228d45c(Obj0228B7B4 *);

void func_ov07_0228B7B4(Obj0228B7B4 *o)
{
    s32 i;

    o->w50 = func_0202A7C4(0x34, o->p28->h8, sub_0228b9f4);
    for (i = 0; i < 4; i++) {
        sub_0202ba14(((s32 *)(o->p1c + 0x160))[i], 0, o->w50);
    }
    for (i = 0; i < 4; i++) {
        sub_0207c034(((s32 *)(o->p1c + 0x160))[i], 0, -1);
        if (i == 0 && o->w34 == o->w3c) {
            sub_0207c034(((s32 *)(o->p1c + 0x160))[i], 2, -1);
        }
        if (i == 1 && (sub_0228d218(o) == 0 || sub_0228d30c(o) == 0)) {
            sub_0207c034(((s32 *)(o->p1c + 0x160))[i], 2, -1);
        }
        if (i == 2 && sub_0228d45c(o) == 0) {
            sub_0207c034(((s32 *)(o->p1c + 0x160))[i], 2, -1);
        }
    }
    sub_0207c034(((s32 *)(o->p1c + 0x160))[o->p28->h8], 1, -1);
    if (o->p28->h8 == 0 && o->w34 == o->w3c) {
        sub_0207c034(((s32 *)(o->p1c + 0x160))[o->p28->h8], 3, -1);
    }
    if (o->p28->h8 == 1 && (sub_0228d218(o) == 0 || sub_0228d30c(o) == 0)) {
        sub_0207c034(((s32 *)(o->p1c + 0x160))[o->p28->h8], 3, -1);
    }
    if (o->p28->h8 == 2 && sub_0228d45c(o) == 0) {
        sub_0207c034(((s32 *)(o->p1c + 0x160))[o->p28->h8], 3, -1);
    }
}
