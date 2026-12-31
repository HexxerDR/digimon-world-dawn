#include "types.h"

typedef struct {
    u8 a;
    u8 b;
    u16 c;
    s32 d;
} ov03_df58_s;

s32 func_0208D3B8(void);
void func_0208D8B4(s32 r, void *t);
s32 func_0222DF9C(void *p0, void *p1, void *p2, s32 p3, s32 p4);

s32 func_ov03_0222DF58(void *a, s32 b, s32 c)
{
    ov03_df58_s s;
    s32 t;
    s32 r;

    s.a = 8;
    s.b = 2;
    s.d = -1;
    s.c = 0x1E6;
    r = func_0208D3B8();
    func_0208D8B4(r, &t);
    return func_0222DF9C(a, &s, &t, b, c);
}
