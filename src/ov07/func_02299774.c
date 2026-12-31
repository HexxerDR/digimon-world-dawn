#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
} Sel02299774;

typedef struct {
    u8 pad0[0x340];
    s32 w340;
} Sub02299774;

typedef struct {
    u8 pad0[0x24];
    Sub02299774 *sub;
    u8 pad1[0x40 - 0x28];
    Sel02299774 *sel;
    u8 pad2[0x6c - 0x44];
    s32 w6c;
} Obj02299774;

extern s16 g_022A44A8[];

void func_02299874(void);
s32 sub_0207a944(u16, s16, s16, s32, u16);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
void sub_0207c034(s32, s32, s32);

void func_ov07_02299774(Obj02299774 *o)
{
    s32 i;
    s32 k;

    o->sub->w340 = sub_0207a944(0x1ff, 0x3e7, 0x3e7, 8, 0);
    o->w6c = func_0202A7C4(0x30, o->sel->h8, func_02299874);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A44A8[k], g_022A44A8[k + 1], g_022A44A8[k + 2], g_022A44A8[k + 3], 0, o->w6c);
        i = i + 1;
        k = k + 4;
    } while (i < 3);
    sub_0207c034(o->sub->w340, o->sel->h8, -1);
}
