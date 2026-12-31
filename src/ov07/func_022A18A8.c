#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
} Res022A18A8;

typedef struct {
    u8 pad0[0x34];
    s32 w34;
} Obj022A18A8;

extern s16 g_022A468A[];

void func_022A19C4(void);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
Res022A18A8 *func_02082478(s32);
void sub_0207a6a4(s32, s32, s32, s32, s32, s32);
void sub_0207c21c(s32, s32);

void func_ov07_022A18A8(Obj022A18A8 *o)
{
    s32 i;
    s32 k;
    Res022A18A8 *r;

    o->w34 = func_0202A7C4(0x32, 0, func_022A19C4);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A468A[k], g_022A468A[k + 1], g_022A468A[k + 2], g_022A468A[k + 3], 0, o->w34);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    r = func_02082478(o->w34);
    r->h50 = 0x20;
    r->h52 = 0x20;
    sub_0207a6a4(0x161, 0xa8, 0, 4, 0, 3);
    sub_0207a6a4(0x162, 0xa8, 0x90, 4, 0, 4);
    sub_0207c21c(3, 0x10);
    sub_0207c21c(4, 0x10);
}
