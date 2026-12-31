#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    s32 w14;
    u16 h18;
    u16 h1a;
} Desc0229A9F4;

typedef struct {
    u8 pad0[0x24];
    u8 *p24;
} Obj0229A9F4;

extern s32 g_022A4828[];
extern s16 g_022A44D8[];
Obj0229A9F4 *func_02082478(s32);

void sub_0204a3a4(Desc0229A9F4 *);

void func_ov07_0229A9F4(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f)
{
    Desc0229A9F4 x;
    u8 arr[5];
    s32 i;
    s32 k;
    u8 *q;
    s32 r;
    Obj0229A9F4 *o;
    u8 *q2;
    s32 j;

    o = func_02082478(g_022A4828[0]);
    i = 0;
    arr[3] = d;
    arr[4] = e;
    arr[0] = a;
    arr[1] = b;
    arr[2] = c;
    __clear(&x, sizeof(x));
    r = *(s32 *)(o->p24 + 0x5c);
    x.b0 = 3;
    x.h2 = 0x180;
    x.h4 = 6;
    x.h18 = 0x20;
    x.h1a = 0x20;
    if (f == 0) {
        q = arr;
        k = 0;
        for (; i < 5; i++) {
            x.h6 = g_022A44D8[k];
            x.h8 = g_022A44D8[k + 1];
            x.ha = 0;
            x.hc = 0;
            x.he = 6;
            x.h10 = 8;
            if (*q != 0) x.w14 = r + 0xc; else x.w14 = 0;
            sub_0204a3a4(&x);
            k += 2;
            q++;
        }
        return;
    }
    q2 = arr + 1;
    for (j = 1; j < 4; j++) {
        s16 *u = g_022A44D8 + (j - 1) * 2;
        x.h6 = u[10];
        x.h8 = u[11];
        x.ha = 0;
        x.hc = 0;
        x.he = 6;
        x.h10 = 8;
        if (*q2 != 0) x.w14 = r + 0xc; else x.w14 = 0;
        sub_0204a3a4(&x);
        q2++;
    }
}
