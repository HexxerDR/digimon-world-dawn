#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x60];
    u8 b60;
    u8 pad1[2];
    s8 b63;
    u8 pad2[2];
    s16 h66;
} Obj022A3744;

typedef struct {
    u16 h0;
    u8 pad2[0x39 - 2];
    u8 b39;
} Ent022A3744;

typedef struct {
    u32 a : 10;
    u32 b : 10;
    u32 rest : 12;
} Bits022A3744;

extern struct {
    u8 pad0[0x10];
    u16 *tbl;
} g_022A4880;
extern struct {
    u8 pad[0x8a];
    s16 h8a;
    s16 h8c;
} g_022A4980;
extern u8 g_020F0DAC[];
extern u8 g_020EF31C[];
extern u8 g_02135A00[];
extern Bits022A3744 g_0213A23C[];
extern u8 g_022A4940[];
extern u8 g_022A4950[];

Ent022A3744 *func_022A2E4C(s32);
void sub_022a3950(void);
s32 sub_0203d714(void *, s32);
void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sub_020330f0(s32);
s32 sub_02033244(s32);
void sub_0203d86c(s32, s32, u8 *, s32);

void func_ov07_022A3744(Obj022A3744 *o)
{
    u16 idx;
    Ent022A3744 *e;
    s32 x;

    idx = g_022A4880.tbl[o->h66 + o->b63];
    e = func_022A2E4C(idx);
    sub_022a3950();
    x = sub_0203d714(g_020F0DAC, e->b39);
    sub_02051724(o->b60, 0x13, 5, 10, 2, x, g_022A4980.h8a * g_022A4980.h8c + 1 + 0x10000, 2, 0x88);
    if (sub_020330f0(e->h0) == 0) {
        x = sub_0203d714(g_020EF31C, 6);
    } else if (sub_02033244(e->h0) == 0) {
        x = (s32)g_02135A00;
    } else {
        x = sub_0203d714(g_020EF31C, 5);
    }
    sub_02051724(o->b60, 0x13, 9, 10, 2, x, g_022A4980.h8a * g_022A4980.h8c + 0x15 + 0x10000, 2, 0x88);
    sub_0203d86c(g_0213A23C[idx].a, 3, g_022A4940, 0);
    sub_02051724(o->b60, 0x1a, 0xb, 3, 2, (s32)g_022A4940, g_022A4980.h8a * g_022A4980.h8c + 0x29 + 0x10000, 2, 0x80);
    sub_0203d86c(g_0213A23C[idx].b, 3, g_022A4950, 0);
    sub_02051724(o->b60, 0x1a, 0xd, 3, 2, (s32)g_022A4950, g_022A4980.h8a * g_022A4980.h8c + 0x2f + 0x10000, 2, 0x80);
}
