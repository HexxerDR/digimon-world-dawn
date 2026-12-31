#include "types.h"
#include "arm9_ca.h"

typedef struct {
    s16 a;
    s16 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s16 x;
    s16 y;
    s16 x0;
    s16 y0;
} S0202BEE8;

s32 func_arm9_0202BEE8(S0202BEE8 *p)
{
    if (p->a >= p->b) {
        p->x = p->x0;
        p->y = p->y0;
        return 0;
    }
    p->e += p->g;
    p->x = (p->e * p->a + p->c) / 4096;
    p->f += p->h;
    p->y = (p->f * p->a + p->d) / 4096;
    p->a++;
    return 1;
}
