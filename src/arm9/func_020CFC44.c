#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u8 pad4[0x18];
    s16 h1c;
    s16 h1e;
} R020CFC44;

typedef struct {
    u8 b0_0 : 1;
    u8 b0_1 : 1;
    u8 pad1[7];
    R020CFC44 *p8;
    s32 wc;
    u8 pad10[0x28];
} T020CFC44;

typedef struct {
    u8 pad[0x1c];
    T020CFC44 *w1c;
} O020CFC44;

extern s32 g_arm9_021F7F80;
extern O020CFC44 *func_arm9_02082478_r(s32);
extern void sub_020d0f9c(s32, s32, s16, s16);

void func_arm9_020CFC44(s32 a, s32 b, s32 c, s32 d)
{
    O020CFC44 *o = func_arm9_02082478_r(g_arm9_021F7F80);
    T020CFC44 *t;
    if (a < 0 || a > 8) {
        return;
    }
    t = &o->w1c[a];
    if (t->b0_0 == 0) {
        return;
    }
    if (b < 0 || b >= t->wc) {
        return;
    }
    if (t->p8[b].w0 < 0) {
        return;
    }
    sub_020d0f9c(t->b0_1 != 1, t->p8[b].w0, c, d);
    t->p8[b].h1c = -1;
    t->p8[b].h1e = -1;
}
