#include "types.h"
#include "arm9_cb.h"

typedef struct { u8 a; u8 b; u8 c; u8 d; } Q_020D2BE8;

extern s32 sub_0203deb4(u16);

void sub_02051724_r__fit(u8, u8, s16, s32 p3, s32, void *, u16, u16, u16);
s32 func_arm9_020D2BE8(u8 w, u16 *p0, s32 cnt, s32 x, Q_020D2BE8 q, s32 n)
{
    s32 i;

    for (i = 0; i < cnt; i++) {
        sub_02051724_r__fit(w, q.a, q.b, q.c, q.d, (void *)sub_0203deb4(p0[i]), n, 2, x);
        q.b += q.d;
        n += q.c * q.d;
    }
    return n;
}
