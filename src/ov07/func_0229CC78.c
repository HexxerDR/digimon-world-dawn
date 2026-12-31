#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x48];
    s32 w48;
    s16 h4c;
} Obj0229CC78;

typedef struct {
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
    s16 h54;
    s16 h56;
    s16 h58;
    s16 h5a;
    s16 h5c;
} Res0229CC78;

extern s16 g_022A45E8[];

void func_0229CF90(void);
void sub_0207a6a4(s32, s32, s32, s32, s32, s32);
void sub_0207c21c(s32, s32);
void sub_0207d260(s32, u16);
void sub_0207c034(s32, s32, s32);
void sub_0207d320(s32, u16);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
Res0229CC78 *func_02082478(s32);

void func_ov07_0229CC78(Obj0229CC78 *o)
{
    s32 i;
    s32 k;
    Res0229CC78 *r;

    sub_0207a6a4(0x1f9, 0xa4, 0x32, 0, 0, 5);
    sub_0207a6a4(0x1f9, 0xb0, 0x54, 0, 0, 4);
    sub_0207a6a4(0x1f9, 0xd8, 0x54, 0, 0, 3);
    sub_0207a6a4(0x1f9, 0xe4, 0x32, 0, 0, 2);
    sub_0207a6a4(0x1f9, 0xc4, 0x1c, 0, 0, 1);
    sub_0207c21c(1, 0x10);
    sub_0207c21c(2, 0x10);
    sub_0207c21c(3, 0x10);
    sub_0207c21c(4, 0x10);
    sub_0207c21c(5, 0x10);
    sub_0207d260(1, 0);
    sub_0207d260(2, 0);
    sub_0207d260(3, 0);
    sub_0207d260(4, 0);
    sub_0207d260(5, 0);
    sub_0207c034(1, 0, -1);
    sub_0207c034(2, 6, -1);
    sub_0207c034(3, 0xe, -1);
    sub_0207c034(4, 0xb, -1);
    sub_0207c034(5, 5, -1);
    o->w48 = func_0202A7C4(0x38, o->h4c, func_0229CF90);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A45E8[k], g_022A45E8[k + 1], g_022A45E8[k + 2], g_022A45E8[k + 3], 0, o->w48);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    r = func_02082478(o->w48);
    r->h50 = 0;
    r->h52 = 1;
    r->h54 = 2;
    r->h56 = 3;
    r->h58 = 4;
    sub_0207d320(1, r->h50 + 0x40);
    sub_0207d320(2, r->h52 + 0x40);
    sub_0207d320(3, r->h54 + 0x40);
    sub_0207d320(4, r->h56 + 0x40);
    sub_0207d320(5, r->h58 + 0x40);
    r->h5a = 0;
    r->h5c = 0;
}
