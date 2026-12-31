#include "types.h"
#include "ov08_x.h"

u8 func_0204E8D4(s32, s32, s32);
u8 func_0204E95C(s32, s32, s32);

typedef struct {
    u8 pad[0xCA];
    u8 a[4];
    u8 b[4];
    u8 c[4];
} Own022857B4;

void func_ov08_022857B4(u8 *p, s32 flag, s32 i, s32 d, s16 e, s16 f, s16 g, s16 h, s16 j2, s16 k2, u16 m, s8 n)
{
    Ov08Spawn30 s;
    Own022857B4 *o = (Own022857B4 *)p;
    u8 *b;
    s8 *q;

    if (flag == 0) {
        s.h0 = 0;
        b = o->b;
        q = (s8 *)&b[i];
        b[i] = func_0204E8D4(d, -1, n);
    } else {
        s.h0 = 1;
        b = o->b;
        q = (s8 *)&b[i];
        b[i] = func_0204E95C(d, -1, n);
    }
    s.w4 = e;
    s.w8 = f;
    s.b0C = *q;
    s.w10 = g;
    s.w14 = h;
    s.w18 = j2;
    s.w1C = k2;
    s.h22 = 0;
    s.h20 = 0;
    s.h24 = m << 1;
    s.h26 = 0;
    s.h28 = 0xFFFF;
    s.w2C = 0;
    o->a[i] = func_0204F510(&s);
    o->c[i] = 1;
}
