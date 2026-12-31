#include "types.h"

typedef struct {
    s16 v[4];
} Cb0206470CSrc;

typedef struct {
    Cb0206470CSrc *src;
    void *g;
    s16 x0;
    s16 x1;
    s16 x2;
    s16 x3;
    s32 q0;
    s32 q1;
    s16 r0;
    s16 r1;
    u8 pad[4];
    u8 f20;
    u8 f21;
} Cb0206470CObj;

extern u8 g_021710DC[];

s32 sub_02028d40(s32, s32);

void func_arm9_0206470C(Cb0206470CObj *o, Cb0206470CSrc *s, u8 f, s16 w, s16 h, s8 d)
{
    s32 t0 = 0;
    s32 t1 = 0;

    o->src = s;
    o->f20 = f;
    o->x0 = s->v[1];
    o->x1 = s->v[3];
    o->x2 = w;
    o->x3 = h;
    o->f21 = 1;
    if (o->f20 == 1) {
        ((s16 *)&t0)[1] = o->x2 - o->x0;
        ((s16 *)&t1)[1] = o->x3 - o->x1;
        o->q0 = sub_02028d40(t0, d);
        o->q1 = sub_02028d40(t1, d);
    }
    o->r0 = 0;
    o->r1 = 0;
    if (o->x2 < o->x0) {
        o->r0 = -1;
    } else if (o->x2 > o->x0) {
        o->r0 = 1;
    }
    if (o->x3 < o->x1) {
        o->r1 = -1;
    } else if (o->x3 > o->x1) {
        o->r1 = 1;
    }
    o->g = g_021710DC;
}
