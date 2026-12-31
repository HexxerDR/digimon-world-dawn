#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x1c];
    u16 *p1c;
    u8 pad1[0x2c - 0x20];
    s32 w2c;
    u8 pad2[0x48 - 0x30];
    s32 w48;
    u8 pad3[0x5e - 0x4c];
    u8 b5e;
    u8 pad4[0x66 - 0x5f];
    s16 h66;
    u8 pad5[0x78 - 0x68];
    s16 h78;
} Obj0229F5C8;

extern struct {
    u8 pad0[0x10];
    u16 *p10;
} g_022A4880;
extern s32 g_022A4960[8];

s32 sub_0207ea2c(s32);
void sub_02060004(s32, void *);
void sub_0229fd44(void);
s32 sub_020330f0(s32);
void sub_0207c21c(s32, s32);
void sub_0207c284(s32, s32);
void sub_022a40f0(u16, s32, s16, s16, u8);
void sub_0204bfa4(s32);

void func_ov07_0229F5C8(Obj0229F5C8 *o)
{
    s32 i;
    s32 no;
    s32 v;

    v = sub_0207ea2c(o->w48);
    if (v == o->h78) {
        return;
    }
    o->h78 = v;
    switch (o->h78) {
    case 0:
        g_022A4880.p10 = o->p1c;
        sub_02060004(o->w2c, g_022A4880.p10);
        sub_0229fd44();
        break;
    case 3:
        g_022A4880.p10 = o->p1c + 0x3a4;
        sub_02060004(o->w2c, g_022A4880.p10);
        sub_0229fd44();
        break;
    case 2:
        g_022A4880.p10 = o->p1c + 0x748;
        sub_02060004(o->w2c, g_022A4880.p10);
        sub_0229fd44();
        break;
    case 1:
        g_022A4880.p10 = o->p1c + 0xaec;
        sub_02060004(o->w2c, g_022A4880.p10);
        sub_0229fd44();
        break;
    case -1:
        g_022A4880.p10 = o->p1c + 0xe90;
        sub_02060004(o->w2c, g_022A4880.p10);
        sub_0229fd44();
        break;
    }
    for (i = 0; i < 8; i++) {
        if (g_022A4880.p10[o->h66 + i] == 0xfffe || g_022A4880.p10[o->h66 + i] == 0xffff || sub_020330f0(g_022A4880.p10[o->h66 + i]) == 0) {
            sub_0207c21c(g_022A4960[i], 0x10);
        } else {
            sub_0207c284(g_022A4960[i], 0x10);
        }
        if (g_022A4880.p10[o->h66 + i] != 0xfffe && g_022A4880.p10[o->h66 + i] != 0xffff) {
            if (o->h78 == 0) {
                no = o->h66 + i;
            } else if (o->h78 == 1 || o->h78 == 2 || o->h78 == 3) {
                for (no = 0; no < 501; no++) {
                    if (o->p1c[no] == g_022A4880.p10[o->h66 + i]) {
                        break;
                    }
                }
            }
            no++;
        } else {
            no = g_022A4880.p10[o->h66 + i];
        }
        sub_022a40f0(no, 0xc, i * 2 + 1, i * 10 + 0x91, o->b5e);
    }
    if (o->h78 == -1) {
        return;
    }
    sub_0204bfa4(0xe);
}
