#include "types.h"
#include "ov07_u.h"

typedef struct {
    s16 a, b, c, d, e, f, g;
} Args7;

s32 func_0207E360(Args7 *);

void func_ov07_022A1070(u8 *p)
{
    Args7 a;
    a.a = 4;
    a.b = 0x92;
    a.c = 0x64;
    a.d = 0x20;
    a.f = 4;
    a.e = 0x30;
    a.g = *(s16 *)(p + 0x78);
    *(s32 *)(p + 0x48) = func_0207E360(&a);
}
