#include "types.h"
#include "ov06_v.h"

typedef struct { u8 a; u8 b; } T2;
typedef struct { u8 a; u8 b; u8 c; } T3;
typedef struct { u8 pad0[0x30]; s32 a[1]; } T022878A8;
typedef struct { u8 pad0[4]; u16 f4; } E022878A8;
typedef struct { u8 pad0[0x20]; s32 f20; } O022878A8;
extern s32 sub_02287734(s32, s32);
extern void sub_022877dc(s32, s32);
extern s32 sub_022877f8(s32);
extern s32 sub_02082090(s32);
extern s32 sub_0202eafc(s32);
extern s32 sub_020ce564(s32);
extern void sub_0202ea00(s32);
extern T022878A8 *sub_020cd158(s32);
extern s32 sub_020cdad8(void);
extern E022878A8 *sub_020cdda0(void *, s32);
extern s16 *sub_020cea24(s32);
extern u8 g_02297ef4[];
extern u8 g_02297ef8[];
extern u8 g_02297f04[];
extern u8 g_021387c8[];
extern u8 g_021393dc[];

s32 func_ov06_022878A8(O022878A8 *o, s32 *out)
{
    s32 a;
    s32 q;
    s32 r;
    s32 k;
    s32 v;
    s32 w;
    T022878A8 *t;
    E022878A8 *e;
    s16 *p;
    a = sub_02287734(o->f20, 8);
    if (a != 0) {
        out[0] = a;
        out[1] = 0;
        out[2] = 0x55;
        sub_022877dc(a, 0x1000);
        return 1;
    }
    a = sub_02287734(o->f20, 4);
    if (a != 0) {
        out[0] = a;
        out[1] = 0;
        out[2] = 0x54;
        sub_022877dc(a, 0x1000);
        return 1;
    }
    a = sub_022877f8(o->f20);
    if (a == 0) {
        return 0;
    }
    k = -1;
    r = sub_02082090((s16)g_02297ef4[3] * 100) / 100;
    if (r < g_02297ef4[0]) {
        q = sub_02082090((s16)((T3 *)g_02297f04)[g_021387c8[0xa28]].c * 100) / 100;
        if (q < ((T3 *)g_02297f04)[g_021387c8[0xa28]].a) {
            k = 0;
        } else if (q < ((T3 *)g_02297f04)[g_021387c8[0xa28]].b) {
            k = 1;
        } else {
            k = 2;
        }
    } else if (r < g_02297ef4[1]) {
        q = sub_02082090((s16)((T2 *)g_02297ef8)[g_021387c8[0xa28]].b * 100) / 100;
        if (q < ((T2 *)g_02297ef8)[g_021387c8[0xa28]].a) {
            k = 3;
        } else {
            k = 4;
        }
    } else if (r < g_02297ef4[2]) {
        k = 5;
    }
    if (k == 0) {
        out[0] = a;
        out[1] = 0;
        out[2] = 0x50;
        return 1;
    }
    if (k == 1) {
        out[0] = a;
        out[1] = 0;
        out[2] = 0x51;
        return 1;
    }
    if (k == 2) {
        out[0] = a;
        out[1] = 0;
        out[2] = 0x52;
        return 1;
    }
    if (k == 3) {
        out[0] = a;
        out[1] = 0;
        out[2] = 0x4e;
        return 1;
    }
    if (k == 4) {
        out[0] = a;
        out[1] = 0;
        out[2] = 0x4f;
        return 1;
    }
    if (k == 5 && sub_0202eafc(o->f20 + 0xbc2) == 0 && sub_020ce564(o->f20) == 0) {
        out[0] = a;
        out[1] = 0;
        out[2] = 0x53;
        sub_0202ea00(o->f20 + 0xbc2);
        return 1;
    }
    t = sub_020cd158(o->f20);
    w = sub_020cdad8();
    if (w == 0) {
        return 0;
    }
    v = t->a[sub_02082090((u16)(w * 100)) / 100];
    e = sub_020cdda0(g_021393dc, v);
    q = e->f4;
    p = sub_020cea24(q);
    if (sub_02082090(0x2710) / 100 < *p) {
        out[0] = a;
        out[1] = v;
        out[2] = q;
        return 1;
    }
    return 0;
}

