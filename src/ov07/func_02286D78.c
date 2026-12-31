#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 ha;
} Sel02286D78;

typedef struct {
    u8 pad0[0x50];
    u8 b50;
} Res02286D78;

typedef struct {
    u8 pad0[0x34];
    Sel02286D78 *sel;
    u8 pad1[0x4c - 0x38];
    s32 w4c;
    u8 pad2[0x78 - 0x50];
    s32 w78;
} Obj02286D78;

extern s16 g_022A42C4[];

void func_02286E70(void);
s32 sub_0207a944(u16, s16, s16, s32, u16);
void sub_0207d320(s32, u16);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
Res02286D78 *func_02082478(s32);

void func_ov07_02286D78(Obj02286D78 *o)
{
    s32 i;
    s32 k;

    o->w78 = sub_0207a944(0x207, 0, 0, 10, 0);
    sub_0207d320(o->w78, 0x3f);
    o->sel->ha = 0;
    o->sel->h8 = o->sel->ha;
    o->w4c = func_0202A7C4(0x10, 0, func_02286E70);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A42C4[k], g_022A42C4[k + 1], g_022A42C4[k + 2], g_022A42C4[k + 3], 0, o->w4c);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    func_02082478(o->w4c)->b50 = 0;
}
