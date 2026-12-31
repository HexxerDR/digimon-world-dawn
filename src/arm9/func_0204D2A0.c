#include "types.h"

typedef struct {
    u8 pad0[8];
    s16 off;
    s16 n;
    u8 pad0c[4];
    s16 sh;
} S0204D2A0;

extern void sub_020075bc(u16 *, u16 *, s32);
extern void sub_0204cc5c(s16, u8 *);

void func_arm9_0204D2A0(u8 *a, S0204D2A0 *s)
{
    u16 d[16];
    u16 b[16];
    u16 c[16];
    s32 i;
    u16 *p0 = (u16 *)a + s->off;
    u16 *p1 = (u16 *)(a + 0x2400) + s->off;
    u16 *p2 = (u16 *)(a + 0x4800) + s->off;

    for (i = 0; i < s->n; i++) {
        s32 j = i + s->sh;
        if (j >= s->n) {
            j -= s->n;
        }
        d[j] = p0[i];
        b[j] = p1[i];
        c[j] = p2[i];
    }
    sub_020075bc(d, p0, s->n * 2);
    sub_020075bc(b, p1, s->n * 2);
    sub_020075bc(c, p2, s->n * 2);
    sub_0204cc5c(s->off, a);
}

