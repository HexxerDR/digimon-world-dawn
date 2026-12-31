#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x28]; s32 f28; } S02295638;
extern void sub_0207ac54(s32);

void func_ov06_02295638(S02295638 *p)
{
    if (p->f28 == -1) {
        return;
    }
    sub_0207ac54(p->f28);
    p->f28 = -1;
}
