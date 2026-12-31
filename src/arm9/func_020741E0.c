#include "types.h"

typedef struct {
    u8 pad0[0x50];
    u16 x[5];
    u16 y[5];
    s32 h[5];
} Sub020741E0;

typedef struct {
    u8 pad0[0x24c];
    Sub020741E0 s;
    u16 a;
    u16 b;
    s32 t;
} D020741E0;

extern D020741E0 g_arm9_0217EA10;
extern s16 g_02119200[];
extern void sub_0207c37c(s32, s32, s32);
extern void sub_02074164(s32, s32, s32);

void func_arm9_020741E0(u16 a, u16 b)
{
    s32 i;
    Sub020741E0 *p;
    s32 k;

    g_arm9_0217EA10.a = a;
    g_arm9_0217EA10.b = b;
    p = &g_arm9_0217EA10.s;
    sub_0207c37c(g_arm9_0217EA10.t, a + 0x18, b + 0x98);
    i = 0;
    k = i;
    do {
        p->x[i] = a;
        p->y[i] = b;
        sub_0207c37c(p->h[i], a + g_02119200[k], b + g_02119200[k + 1]);
        i++;
        k += 2;
    } while (i < 5);
    sub_02074164(0, a, b);
    sub_02074164(1, a, b);
    sub_02074164(2, a, b);
    sub_02074164(3, a, b);
    sub_02074164(4, a, b);
    sub_02074164(5, a, b);
}