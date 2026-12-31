#include "types.h"

typedef struct {
    u8 pad0[0x3c];
    s32 h3c;
} Obj022A2118;

void func_0202B404(s32);

void func_ov07_022A2118(Obj022A2118 *o)
{
    if (o->h3c == -1) {
        return;
    }
    func_0202B404(o->h3c);
    o->h3c = -1;
}
