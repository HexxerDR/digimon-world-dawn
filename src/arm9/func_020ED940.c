#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x28];
    s32 w28;
    u8 pad2c[0x18];
    s32 *p44;
    s32 *p48;
} O20ED940;

extern s32 sub_020eb31c(O20ED940 *, s32 *);
extern void sub_020CD744(s32);
extern s32 sub_02030ab0(s32);
extern void sub_020309a4(s32, s32);
extern void sub_020cd630(s32, s32);

void func_arm9_020ED940(O20ED940 *o)
{
    s32 *p5;
    s32 k1;
    s32 k2;
    s32 v1;
    s32 v2;
    s32 *p7;
    s32 t;

    p7 = o->p48;
    v1 = -1;
    v2 = -1;
    p5 = o->p44;
    switch (sub_020eb31c(o, p7)) {
    case 0:
    default: k1 = 2; break;
    case 1: k1 = 3; break;
    case 2: k1 = 4; break;
    case 3: k1 = 5; break;
    case 4: k1 = 1; break;
    case 5: k1 = 6; break;
    }
    switch (sub_020eb31c(o, o->p44)) {
    case 0:
    default: k2 = 2; break;
    case 1: k2 = 3; break;
    case 2: k2 = 4; break;
    case 3: k2 = 5; break;
    case 4: k2 = 1; break;
    case 5: k2 = 6; break;
    }
    sub_020CD744(*p5);
    t = sub_02030ab0(*p5);
    if (t != -1) v2 = t;
    sub_020CD744(*p7);
    t = sub_02030ab0(*p7);
    if (t != -1) v1 = t;
    switch (k1) {
    case 0: break;
    case 1: sub_020309a4(v1, *p5); break;
    case 2: sub_020cd630(o->w28, *p5); break;
    case 3: sub_020cd630(o->w28 + 0x78, *p5); break;
    case 4: sub_020cd630(o->w28 + 0xf0, *p5); break;
    case 5: sub_020cd630(o->w28 + 0x168, *p5); break;
    case 6: break;
    }
    switch (k2) {
    case 0: break;
    case 1: sub_020309a4(v2, *p7); return;
    case 2: sub_020cd630(o->w28, *p7); return;
    case 3: sub_020cd630(o->w28 + 0x78, *p7); return;
    case 4: sub_020cd630(o->w28 + 0xf0, *p7); return;
    case 5: sub_020cd630(o->w28 + 0x168, *p7); return;
    case 6: break;
    default: break;
    }
}
