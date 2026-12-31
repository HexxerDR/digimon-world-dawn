#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x324];
    s32 w324[5];
} In022978F0;

typedef struct {
    u8 pad0[8];
    s16 h8;
} Mid022978F0;

typedef struct {
    u8 pad0[0x24];
    In022978F0 *p24;
    u8 pad1[0x2c - 0x28];
    Mid022978F0 *p2c;
    u8 pad2[0x54 - 0x30];
    s32 w54;
} Obj022978F0;

typedef struct {
    u8 pad0[0x50];
    u8 b50;
} Res022978F0;

extern s16 g_022A4520[];

void func_02297C24(void);
s32 sub_0207a944(u16, s32, s32, s32, u16);
void sub_0207c21c(s32, s32);
void sub_0207d260(s32, u16);
void sub_0207c034(s32, s32, s32);
void sub_0207d320(s32, u16);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
Res022978F0 *func_02082478(s32);

void func_ov07_022978F0(Obj022978F0 *o)
{
    s32 i;
    s32 j;
    s32 k;
    Res022978F0 *r;
    u8 *p;

    o->p24->w324[0] = sub_0207a944(0x1f9, 0xc4, 0x1c, 5, 0);
    o->p24->w324[1] = sub_0207a944(0x1f9, 0xe4, 0x32, 5, 0);
    o->p24->w324[2] = sub_0207a944(0x1f9, 0xd8, 0x54, 5, 0);
    o->p24->w324[3] = sub_0207a944(0x1f9, 0xb0, 0x54, 5, 0);
    o->p24->w324[4] = sub_0207a944(0x1f9, 0xa4, 0x32, 5, 0);
    i = 0;
    do {
        sub_0207c21c(o->p24->w324[i], 0x10);
        sub_0207d260(o->p24->w324[i], 0);
        i++;
    } while (i < 5);
    sub_0207c034(o->p24->w324[0], 0, -1);
    sub_0207c034(o->p24->w324[1], 6, -1);
    sub_0207c034(o->p24->w324[2], 0xc, -1);
    sub_0207c034(o->p24->w324[3], 9, -1);
    sub_0207c034(o->p24->w324[4], 3, -1);
    o->w54 = func_0202A7C4(0x38, o->p2c->h8, func_02297C24);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A4520[k], g_022A4520[k + 1], g_022A4520[k + 2], g_022A4520[k + 3], 0, o->w54);
        i = i + 1;
        k = k + 4;
    } while (i < 5);
    r = func_02082478(o->w54);
    r->b50 = 0;
    p = &r->b50;
    for (j = 0; j < 5; j++) {
        p[j + 1] = j;
    }
    sub_0207d320(o->p24->w324[0], p[1] + 0x40);
    sub_0207d320(o->p24->w324[1], p[2] + 0x40);
    sub_0207d320(o->p24->w324[2], p[3] + 0x40);
    sub_0207d320(o->p24->w324[3], p[4] + 0x40);
    sub_0207d320(o->p24->w324[4], p[5] + 0x40);
    p[6] = 0;
    p[7] = 0;
    *(s16 *)(p + 8) = 0;
    *(s16 *)(p + 10) = 0;
    p[12] = 1;
}
