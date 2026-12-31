#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x2e];
    s16 h2e;
    u8 pad30[2];
    u8 b32;
} Q_02065564;

typedef struct {
    u8 pad0[0xc];
    u16 hc;
} G_02065564;

extern G_02065564 g_02170F38;
extern s16 g_02173DC0[][0x100];
extern u8 *func_arm9_02062338(s32);

void func_arm9_02065564(void)
{
    u8 *p = func_arm9_02062338(g_02170F38.hc);
    Q_02065564 *q;
    if (p == 0) {
        return;
    }
    q = (Q_02065564 *)(p + 0xf0);
    g_02173DC0[q->b32][q->h2e] = -1;
    q->h2e = q->h2e + 1;
    g_02170F38.hc = 0xffff;
}
