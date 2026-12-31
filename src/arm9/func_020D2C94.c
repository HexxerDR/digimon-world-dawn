#include "types.h"
#include "arm9_cb.h"

typedef struct { u8 a; u8 b; u8 c; u8 d; } Q_020D2C94;

extern void sub_0207f064(u8, u8, s32, s32, u16, s32, u8);

s32 func_arm9_020D2C94(s32 p0, s32 p1, Q_020D2C94 q, s32 n)
{
    sub_0207f064(q.a, q.b, p0, 2, n, p1, q.c);
    return q.d * q.c + n;
}
