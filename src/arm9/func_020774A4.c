#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[8];
    s32 w1c;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    s16 h2c;
    s16 h2e;
    s16 h30;
    s16 h32;
    s16 h34;
    u8 b36;
    u8 b37;
    s16 *p38;
    s16 h3c;
    s16 h3e;
    s32 w40;
    u8 b44;
} Obj020774A4;

extern s32 g_arm9_02181C18[];
extern u8 g_arm9_020776A8[];
extern Obj020774A4 *sub_02082320(void *, s32);
extern s32 sub_020824b8(Obj020774A4 *);
extern s16 *sub_0207c2f4(s32);

s32 func_arm9_020774A4(s32 a, s16 *q)
{
    Obj020774A4 *o;
    s32 *p;
    s32 i;
    s16 v;
    s16 x;
    s32 d;

    p = 0;
    for (i = 0; i < 8; i++) {
        if (g_arm9_02181C18[i] == -1) {
            p = &g_arm9_02181C18[i];
            break;
        }
    }
    if (p == 0) {
        return -1;
    }
    o = sub_02082320(g_arm9_020776A8, 0x11f);
    o->w10 = 0;
    o->w1c = sub_020824b8(o);
    *p = o->w1c;
    o->h20 = 0;
    o->h22 = 0;
    o->h24 = 0;
    v = q[2] - q[1];
    if (v < 0) {
        v = 0;
    }
    o->h28 = v;
    x = q[0];
    if (x > v) {
        x = v;
    } else if (x < 0) {
        x = 0;
    }
    o->h26 = x;
    o->h2a = q[3];
    o->h2c = q[4];
    o->h2e = q[3] + q[5];
    o->h30 = q[4] + q[6];
    o->h32 = q[5];
    o->h34 = q[6];
    o->b36 = 0;
    o->b37 = 0;
    if (o->h26 > o->h28) {
        o->b36 = 1;
    }
    if (o->h26 < o->h28) {
        o->b37 = 1;
    }
    o->p38 = sub_0207c2f4(*(s32 *)(q + 8));
    o->p38[1] = o->h2a + q[10];
    d = o->h26 * 100 / o->h28;
    o->p38[3] = q[11] + (o->h2c + o->h34 * d / 100);
    o->h3c = q[10];
    o->h3e = q[11];
    o->w40 = a;
    o->b44 = 0;
    return *p;
}
