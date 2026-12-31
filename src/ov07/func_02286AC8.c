#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 ha;
} Sel02286AC8;

typedef struct {
    u8 pad0[0x2c];
    Sel02286AC8 *src;
    u8 pad1[0x34 - 0x30];
    Sel02286AC8 *sel;
    u8 pad2[0x4c - 0x38];
    s32 w4c;
    u8 pad3[0x74 - 0x50];
    s32 w74;
} Obj02286AC8;

extern s16 g_022A4304[];

void func_02286BDC(void);
s32 sub_0207a944(u16, s32, s32, s32, u16);
void sub_0207d320(s32, u16);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s32, s32, s32, s32, s32, s32);

void func_ov07_02286AC8(Obj02286AC8 *o)
{
    s32 i;
    s32 k;

    o->w74 = sub_0207a944(0x204, 0x30, (o->src->h8 * 2 + 5) * 8, 10, 0);
    sub_0207d320(o->w74, 0x3f);
    o->sel->ha = 0;
    o->sel->h8 = o->sel->ha;
    o->w4c = func_0202A7C4(0x10, 0, func_02286BDC);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A4304[k] + 0x30, g_022A4304[k + 1] + (o->src->h8 * 2 + 5) * 8 + 0x10, g_022A4304[k + 2], g_022A4304[k + 3], 0, o->w4c);
        i = i + 1;
        k = k + 4;
    } while (i < 3);
}
