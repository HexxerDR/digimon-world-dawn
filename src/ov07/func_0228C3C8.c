#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x60];
    s32 w60[5];
    u8 pad1[0xb0 - 0x74];
    s32 wb0[5];
    u8 pad2[0x17c - 0xc4];
    s32 w17c[5];
    u8 pad3[0x1e0 - 0x190];
    s16 h1e0;
    s16 h1e2;
    s16 h1e4[5];
    s16 h1ee[5];
    u8 pad4[0x234 - 0x1f8];
    s32 w234[5];
} In0228C3C8;

typedef struct {
    u8 pad0[8];
    s16 h8;
} Q0228C3C8;

typedef struct {
    u8 pad0[0x1c];
    In0228C3C8 *p1c;
    u8 pad1a[4];
    Q0228C3C8 *p24;
    u8 pad1[0x34 - 0x28];
    s32 w34;
    s32 w38;
    s32 w3c;
} Obj0228C3C8;

extern u16 g_022A4422[];

s32 sub_02030698(void);
s32 sub_02060560(u16, s16, s16, u16);
void sub_0207c284(s32, s32);

void func_ov07_0228C3C8(Obj0228C3C8 *o, s32 flag)
{
    s16 loc[10];
    s16 j;
    s32 k;
    s32 i;
    s32 h;

    {
        u32 n;
        s16 *a;
        u16 *b;
        a = loc;
        b = g_022A4422;
        n = 5;
        do {
            u16 t0 = b[0], t1 = b[1];
            b += 2;
            a[0] = t0;
            a[1] = t1;
            a += 2;
        } while (--n);
    }
    j = 0;
    i = 0;
    k = 0;
    do {
        o->p1c->h1e4[i] = loc[k];
        o->p1c->h1ee[i] = loc[k + 1];
        if (o->p1c->w234[i] != -1) {
            h = sub_02030698();
            o->p1c->w17c[i] = sub_02060560(h, o->p1c->h1e0 + o->p1c->h1e4[i], o->p1c->h1e2 + o->p1c->h1ee[i], i);
            if (i > 0) {
                sub_0207c284(o->p1c->w60[i], 0x10);
            }
            sub_0207c284(o->p1c->wb0[i], 0x10);
            if (flag == 0) {
                o->w34 = o->p1c->w17c[i];
                o->w3c = o->p1c->w17c[i];
                o->w38 = o->p1c->w234[i];
                o->p24->h8 = j;
                j = j + 1;
            }
        } else {
            o->p1c->w17c[i] = 0xffff;
        }
        i++;
        k += 2;
    } while (i < 5);
}
