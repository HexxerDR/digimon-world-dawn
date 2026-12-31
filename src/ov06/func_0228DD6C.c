#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x24]; u32 f24; u8 pad28[0x5c]; s32 f84; } S0228DD6C;
extern void sub_020d0f7c(s32, s32);

void func_ov06_0228DD6C(S0228DD6C *p)
{
    if (p->f84 < 0) {
        return;
    }
    sub_020d0f7c((p->f24 & 1) == 0, p->f84);
    p->f84 = -1;
}
