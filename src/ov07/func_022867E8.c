#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x48];
    s32 w48;
    u8 pad1[0x6c - 0x4c];
    s32 w6c;
    s32 w70;
} Obj022867E8;

typedef struct {
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
} Res022867E8;

extern s16 g_022A42F4[];

void func_02286928(void);
s32 sub_0207a944(u16, s32, s32, s32, u16);
void sub_0207c21c(s32, s32);
void sub_0207d320(s32, u16);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
Res022867E8 *func_02082478(s32);

void func_ov07_022867E8(Obj022867E8 *o)
{
    s32 i;
    s32 k;
    Res022867E8 *r;

    o->w6c = sub_0207a944(0x161, 0x78, 0x20, 0xd, 0);
    sub_0207c21c(o->w6c, 0x10);
    sub_0207d320(o->w6c, 0x3f);
    o->w70 = sub_0207a944(0x162, 0x78, 0x88, 0xd, 0);
    sub_0207c21c(o->w70, 0x10);
    sub_0207d320(o->w70, 0x3f);
    o->w48 = func_0202A7C4(0x30, 0, func_02286928);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A42F4[k], g_022A42F4[k + 1], g_022A42F4[k + 2], g_022A42F4[k + 3], 0, o->w48);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    r = func_02082478(o->w48);
    r->h50 = 0x20;
    r->h52 = 0x20;
}
