#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[0xe];
    s16 a;
    s16 b;
} Ent;

Ent *func_0204FBDC(u8);
void func_0204FBF8(u8, s32, s32);

BOOL func_ov07_022A0E34(u8 *p)
{
    BOOL r = 0;
    Ent *e = func_0204FBDC(*(u8 *)(p + 0x61));
    s32 v;
    s32 a, b;
    if (e == NULL) {
        return 1;
    }
    b = e->b;
    a = e->a;
    v = (s16)(b + 1);
    if (v >= 33) {
        v = 33;
        r = 1;
    }
    func_0204FBF8(*(u8 *)(p + 0x61), a, v);
    return r;
}
