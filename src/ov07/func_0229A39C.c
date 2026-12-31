#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[8];
    s16 h08;
    s16 h0a;
} Id0229A39C;

typedef struct {
    u8 pad0[0x33c];
    s32 w33c;
} Q0229A39C;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad1[2];
    s16 h6;
} Spr0229A39C;

typedef struct {
    u8 pad0[0x24];
    Q0229A39C *p24;
    u8 pad1[0x3c - 0x28];
    Id0229A39C *p3c;
    Id0229A39C *p40;
    Id0229A39C *p44;
    u8 pad2[0x60 - 0x48];
    s32 w60;
} Obj0229A39C;

extern const s16 g_022A4548[];

void func_ov07_0229A580(void);
s32 sub_0207a944(u16, s32, s32, s32, u16);
Spr0229A39C *sub_0207c2f4(s32);
void sub_0207c034(s32, s32, s32);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s32, s32, s32, s32, s32);

void func_ov07_0229A39C(Obj0229A39C *o)
{
    Id0229A39C *ids;
    s32 i;
    Spr0229A39C *sp;
    s32 id;

    ids = o->p44;
    id = ids->h08;
    if (id == 5) {
        o->p24->w33c = sub_0207a944(0x206, g_022A4548[id * 4], g_022A4548[id * 4 + 1] + 0x10, 7, 0);
        sp = sub_0207c2f4(o->p24->w33c);
        sub_0207c034(o->p24->w33c, 3, -1);
    } else {
        o->p24->w33c = sub_0207a944(0x206, g_022A4548[id * 4], g_022A4548[id * 4 + 1], 7, 0);
        sp = sub_0207c2f4(o->p24->w33c);
    }
    o->p3c->h0a = 0;
    o->p3c->h08 = o->p3c->h0a;
    o->w60 = func_0202A7C4(0x30, o->p3c->h08, func_ov07_0229A580);
    if (ids->h08 == 5) {
        for (i = 0; i < 3; i++) {
            func_0202B93C(sp->h2, sp->h6 + i * 0x10 - 0x38, 0x50, 0x10, 0, o->w60);
        }
    } else {
        for (i = 0; i < 3; i++) {
            func_0202B93C(sp->h2, sp->h6 + i * 0x10 + 0x18, 0x50, 0x10, 0, o->w60);
        }
    }
}
