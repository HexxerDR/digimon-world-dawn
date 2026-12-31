#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x30];
    s32 h30;
    u8 pad1[0x63 - 0x34];
    s8 b63;
} Obj022A1AF8;

typedef struct {
    u8 pad[0x50];
    s16 a50;
    s16 a52;
    u8 pad1[0x5a - 0x54];
    s16 a5a;
    s16 a5c;
    s16 a5e;
} Ent022A1AF8;

extern s16 g_022A470C[];

void func_022A1BC4(void);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
Ent022A1AF8 *func_02082478(s32);

void func_ov07_022A1AF8(Obj022A1AF8 *o)
{
    s32 i;
    s32 k;
    Ent022A1AF8 *e;

    o->h30 = func_0202A7C4(0x32, o->b63, func_022A1BC4);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A470C[k], g_022A470C[k + 1], g_022A470C[k + 2], g_022A470C[k + 3], 0, o->h30);
        i = i + 1;
        k = k + 4;
    } while (i < 8);
    e = func_02082478(o->h30);
    e->a50 = 0x20;
    e->a52 = 0x20;
    e->a5a = 0x40;
    e->a5c = -4;
    e->a5e = 0;
}
