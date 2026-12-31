#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
} Sel02298914;

typedef struct {
    u8 pad0[0x30];
    Sel02298914 *sel;
    u8 pad1[0x58 - 0x34];
    s32 w58;
    u8 pad2[0x9c - 0x5c];
    s32 w9c;
} Obj02298914;

extern s16 g_022A4578[];

void func_02298A38(void);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
void func_02082478(s32);
void func_0204C8AC(s32, s16, s16);
s32 sub_0207a944(u16, s16, s16, s32, u16);
void sub_0207c034(s32, s32, s32);
void sub_0207d320(s32, u16);

void func_ov07_02298914(Obj02298914 *o)
{
    s32 i;
    s32 k;

    o->sel->h8 = 0;
    o->w58 = func_0202A7C4(0x3a, o->sel->h8, func_02298A38);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A4578[k], g_022A4578[k + 1], g_022A4578[k + 2], g_022A4578[k + 3], 0, o->w58);
        i = i + 1;
        k = k + 4;
    } while (i < 6);
    func_02082478(o->w58);
    func_0204C8AC(o->sel->h8 + 0x31, 1, 8);
    o->w9c = sub_0207a944(0xea, 0x3e7, 0x3e7, 0xc, 0);
    sub_0207c034(o->w9c, 1, -1);
    sub_0207d320(o->w9c, 0);
}
