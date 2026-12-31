#include "types.h"

typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u16 f4;
    u16 f6;
    s16 f8;
} E02067FA8;

extern E02067FA8 g_arm9_0217EA5C[];

void func_arm9_02067FA8(u8 *p)
{
    s32 i;
    E02067FA8 *e;
    for (i = 0; i < 8; i++) {
        if (g_arm9_0217EA5C[i].f2 == 0) break;
    }
    if (i == 8) return;
    g_arm9_0217EA5C[i].f0 = 0;
    e = &g_arm9_0217EA5C[i];
    e->f2 = 1;
    e->f2 |= p[1];
    e->f3 = p[0];
    e->f4 = 100;
    e->f6 = 100;
    e->f8 = -15;
}
