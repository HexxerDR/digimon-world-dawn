#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
} Sel0229A780;

typedef struct {
    u8 pad0[0x344];
    s32 w344;
} Sub0229A780;

typedef struct {
    u8 pad0[0x24];
    Sub0229A780 *sub;
    u8 pad1[0x48 - 0x28];
    Sel0229A780 *sel;
    u8 pad2[0x64 - 0x4c];
    s32 w64;
} Obj0229A780;

extern s16 g_022A4760[];

void func_0229A870(void);
s32 sub_0207a944(u16, s16, s16, s32, u16);
void sub_0207d320(s32, u16);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);

void func_ov07_0229A780(Obj0229A780 *o)
{
    s32 i;
    s32 k;

    o->sub->w344 = sub_0207a944(0x207, 0, 0, 10, 0);
    sub_0207d320(o->sub->w344, 0x3f);
    o->sel->h8 = 0;
    o->w64 = func_0202A7C4(0x30, o->sel->h8, func_0229A870);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A4760[k], g_022A4760[k + 1], g_022A4760[k + 2], g_022A4760[k + 3], 0, o->w64);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
}
