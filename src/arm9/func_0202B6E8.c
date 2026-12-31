#include "types.h"

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} Rect;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x8c];
    u8 *w94;
} O0202B6E8;

typedef struct {
    s16 x;
    s16 y;
} Pt0202B6E8;

extern O0202B6E8 *func_arm9_02062370(s32);
extern void sub_0207edac(Pt0202B6E8 *, Pt0202B6E8 *, s32, s32);

Rect func_arm9_0202B6E8(s32 id)
{
    Rect r;
    Pt0202B6E8 p1;
    Pt0202B6E8 p0;
    O0202B6E8 *o;

    o = func_arm9_02062370(id);
    if (o == 0) {
        r.a = 0x78;
        r.b = 0x58;
        r.c = 0x10;
        r.d = 0x10;
    } else {
        s32 ex;
        sub_0207edac(&p1, &p0, 0, 0);
        r.c = *(s16 *)(o->w94 + 4) * 2;
        r.d = *(s16 *)(o->w94 + 6);
        if (r.d < 1) {
            r.d = 0x40;
        }
        r.a = (o->h2 - p1.y) - r.c / 2;
        r.b = (o->h6 - p0.y) - r.d;
    }
    return r;
}

