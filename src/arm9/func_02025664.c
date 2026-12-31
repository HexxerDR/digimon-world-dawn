#include "types.h"
#include "arm9_lib9.h"

typedef struct {
    u8 pad[4];
    u8 n;
} Obj5664;

s32 sub_020255a8(Obj5664 *o, s32 n);
void sub_02025614(Obj5664 *o, s32 n);

void func_arm9_02025664(Obj5664 *o, s32 n)
{
    s32 r;
    if (n <= 0) {
        return;
    }
    if (n >= o->n) {
        return;
    }
    r = sub_020255a8(o, n);
    o->n = n;
    if (r < 0) {
        return;
    }
    sub_02025614(o, n);
}
