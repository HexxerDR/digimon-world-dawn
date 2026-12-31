#include "types.h"
#include "arm9_cb.h"

typedef struct { u8 a; u8 b; u8 c; u8 d; } Q_020D2B48;

extern s32 sub_0203deb4(u16);
extern void sub_0207f064(u8, u8, s32, s32, u16, s32, u8);

s32 func_arm9_020D2B48(u16 *p0, s32 cnt, s32 x, Q_020D2B48 q, s32 n)
{
    s32 i;
    i = 0;
    for (; i < cnt; i++) {
        sub_0207f064(q.a, q.b, sub_0203deb4(p0[i]), 2, n, x, q.c);
        q.b += q.d;
        n += q.d * q.c;
    }
    return n;
}



