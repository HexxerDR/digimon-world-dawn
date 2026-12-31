#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[0xc]; s32 f2c; s32 f30; } S02292E54;

void func_ov06_02292E54(S02292E54 *p)
{
    p->f1c = 0;
    p->f2c = 0;
    p->f30 = 0;
}
