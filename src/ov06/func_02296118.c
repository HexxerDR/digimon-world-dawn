#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x20]; s32 f20; u8 pad24[4]; struct { u8 pad[0x72]; s16 f72; } *f28; s32 f2c; u8 f30; u8 pad31[7]; s32 f38; s32 f3c; u8 pad40[8]; s16 f48; s16 f4a; } Obj02296118;
typedef struct { u8 pad0[2]; s16 f2; u8 pad4[2]; s16 f6; } Pos02296118;
typedef struct { u8 pad0[2]; s16 f2; u8 pad4[0x2c]; u8 f30; } Spr02296118;
typedef struct { s16 x; s16 y; } P02296118;
extern Obj02296118 *sub_0208245c(void);
extern Pos02296118 *sub_02062370(s32);
extern void sub_0207edac(P02296118 *, P02296118 *, s32, s32);
extern void sub_0205353c(void *);
extern Spr02296118 *sub_0207c338(s32);
extern void sub_0207c078(s32, s32, s8);

void func_ov06_02296118(void)
{
    Obj02296118 *o = sub_0208245c();
    Pos02296118 *p = sub_02062370(o->f20);
    P02296118 a;
    P02296118 b;
    Spr02296118 *s;
    s16 t;
    sub_0207edac(&a, &b, 0, 0);
    o->f3c = o->f28->f72 * 0x14;
    if (o->f3c != o->f38) {
        if (o->f3c > o->f38) {
            o->f38 = o->f38 + 1;
        } else {
            o->f38 = o->f38 - 1;
        }
    }
    o->f48 = p->f2 - a.y - 0xb;
    o->f4a = p->f6 - b.y;
    sub_0205353c(&o->f30);
    s = sub_0207c338(o->f2c);
    s->f2 = p->f2 - a.y;
    ((s16 *)s)[3] = p->f6 - b.y;
    t = (o->f3c == 100);
    if (s->f30 != t) {
        o->f30 = (t == 1) ? 2 : 4;
        sub_0207c078(o->f2c, t, 1);
    }
}
