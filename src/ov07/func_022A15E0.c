#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x38];
    s32 h38;
} Obj022A15E0;

typedef struct {
    u8 pad[0x50];
    s16 a;
    s16 b;
} Ent022A15E0;

extern s16 g_022A46BC[];

void func_022A1694(void);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
Ent022A15E0 *func_02082478(s32);

void func_ov07_022A15E0(Obj022A15E0 *o)
{
    s32 i;
    s32 k;
    Ent022A15E0 *e;

    o->h38 = func_0202A7C4(0x32, 0, func_022A1694);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A46BC[k], g_022A46BC[k + 1], g_022A46BC[k + 2], g_022A46BC[k + 3], 0, o->h38);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    e = func_02082478(o->h38);
    e->a = 0x20;
    e->b = 0x20;
}
