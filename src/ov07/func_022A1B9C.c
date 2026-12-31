#include "types.h"

typedef struct {
    u8 pad0[0x30];
    s32 h30;
} Obj022A1B9C;

void func_0202B404(s32);

void func_ov07_022A1B9C(Obj022A1B9C *o)
{
    if (o->h30 == -1) {
        return;
    }
    func_0202B404(o->h30);
    o->h30 = -1;
}
