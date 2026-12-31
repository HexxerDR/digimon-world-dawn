#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[0xe];
    s16 a;
    s16 b;
} Ent;

Ent *func_0204FBDC(u8);
void func_0204FBF8(u8, s32, s32);

BOOL func_ov07_022A0D48(u8 *p)
{
    BOOL r = 0;
    Ent *e = func_0204FBDC(*(u8 *)(p + 0x5f));
    s32 v;
    s32 a, b;
    if (e == NULL) {
        return 1;
    }
    a = e->a;
    b = e->b;
    v = (s16)(a - 1);
    if (v <= 17) {
        v = 17;
        r = 1;
    }
    func_0204FBF8(*(u8 *)(p + 0x5f), v, b);
    return r;
}
