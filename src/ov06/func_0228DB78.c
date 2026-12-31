#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x24]; u32 f24; u8 pad28[8]; u8 f30; u8 pad31[0xb]; s16 f3c; s16 f3e; } S0228DB78;
extern void sub_020d131c(s32, s16, s16, s32);

void func_ov06_0228DB78(S0228DB78 *p)
{
    if (p->f30 == 2) {
        return;
    }
    sub_020d131c((p->f24 & 1) == 0, p->f3c, p->f3e, -1);
}
