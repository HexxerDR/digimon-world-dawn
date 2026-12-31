#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x40];
    s32 w40;
} Obj022A237C;

typedef struct {
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
    u8 pad1[0x5e - 0x54];
    s16 h5e;
} Res022A237C;

extern s16 g_022A46AC[];

void func_022A24E4(void);
s32 func_0202A7C4(s32, s32, void (*)(void));
void sub_0207a6a4(s32, s32, s32, s32, s32, s32);
void sub_0207d260(s32, u16);
void sub_0207c21c(s32, s32);
void func_0202B93C(s16, s16, s16, s16, s32, s32);
Res022A237C *func_02082478(s32);
s32 func_020824B8(Res022A237C *);
void sub_0202bca4(s32, s32);

void func_ov07_022A237C(Obj022A237C *o)
{
    s32 i;
    s32 k;
    Res022A237C *r;
    s32 v;

    o->w40 = func_0202A7C4(0x3c, 0, func_022A24E4);
    sub_0207a6a4(0x16b, 0, 0x4e, 9, 0, 0xc);
    sub_0207d260(0xc, 2);
    sub_0207a6a4(0x16a, 0x72, 0x5c, 9, 0, 0xd);
    sub_0207d260(0xc, 2);
    sub_0207c21c(0xc, 0x10);
    sub_0207c21c(0xd, 0x10);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A46AC[k], g_022A46AC[k + 1], g_022A46AC[k + 2], g_022A46AC[k + 3], 0, o->w40);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    r = func_02082478(o->w40);
    r->h50 = 0x20;
    r->h52 = 0x20;
    r->h5e = 0;
    v = func_020824B8(r);
    sub_0202bca4(0, v);
    sub_0202bca4(1, v);
}
