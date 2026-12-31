#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
} Sel02298D0C;

typedef struct {
    u8 pad0[0x34c];
    s32 w34c;
} Sub02298D0C;

typedef struct {
    u8 pad0[0x24];
    Sub02298D0C *sub;
    u8 pad1[0x34 - 0x28];
    Sel02298D0C *sel;
    u8 pad2[0x58 - 0x38];
    s32 w58;
} Obj02298D0C;

extern s16 g_022A44F8[];

void func_02298E34(void);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
void func_02082478(s32);
void func_0204C8AC(s32, s16, s16);
s32 sub_0207a944(u16, s16, s16, s32, u16);
void sub_0207c034(s32, s32, s32);

void func_ov07_02298D0C(Obj02298D0C *o)
{
    s32 i;
    s32 k;

    o->sel->h8 = 0;
    o->w58 = func_0202A7C4(0x30, o->sel->h8, func_02298E34);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A44F8[k], g_022A44F8[k + 1], g_022A44F8[k + 2], g_022A44F8[k + 3], 0, o->w58);
        i = i + 1;
        k = k + 4;
    } while (i < 5);
    func_02082478(o->w58);
    func_0204C8AC(o->sel->h8 + 0x37, 1, 8);
    o->sub->w34c = sub_0207a944(0x1f6, 200, 0x70, 4, 0);
    sub_0207c034(o->sub->w34c, 2, -1);
}
