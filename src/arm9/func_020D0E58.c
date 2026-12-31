#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u8 pad[0x18];
    s16 h1c;
    s16 h1e;
} E020D0E58;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 pad1[7];
    E020D0E58 *e;
    u8 pad2[0x24];
    s32 w30;
} O020D0E58;

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
} Q020D0E58;

extern void sub_020d05f8_r(Q020D0E58 *);
void func_arm9_020D0E58(O020D0E58 *o, Q020D0E58 *q)
{
    s32 idx = q->h2;
    s32 a = q->h8;
    s32 b = q->ha;
    sub_020d0f9c(o->b1 != 1, o->e[idx].w0, q->h4, q->h6);
    if (a > 0) {
        o->e[idx].h1c = a;
        o->e[idx].h1e = b;
    } else {
        o->e[idx].h1c = -1;
        o->e[idx].h1e = -1;
    }
    o->w30 = 1;
    sub_020d05f8_r(q);
}
