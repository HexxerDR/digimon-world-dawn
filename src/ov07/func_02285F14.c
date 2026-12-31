#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x28];
    s16 id;
    u8 pad1[0x40 - 0x2a];
    s32 h40;
    u8 pad2[0x68 - 0x44];
    s32 h68;
} Obj02285F14;

extern s16 g_022A42D4[];

void func_02285FC8(void);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
void sub_0207c034(s32, s32, s32);

void func_ov07_02285F14(Obj02285F14 *o)
{
    s32 i;
    s32 k;

    o->h40 = func_0202A7C4(0x30, o->id, func_02285FC8);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A42D4[k], g_022A42D4[k + 1], g_022A42D4[k + 2], g_022A42D4[k + 3], 0, o->h40);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    sub_0207c034(o->h68, o->id + 1, -1);
}
