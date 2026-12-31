#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[0xc]; s32 f2c; s32 f30[8]; } S02293638;
extern void sub_0204ef08(s32, s32, s32);

void func_ov06_02293638(S02293638 *p)
{
    s32 i;
    sub_0204ef08(0, -1, 0xe);
    for (i = 0; i < 8; i++) {
        p->f30[i] = i;
    }
    p->f2c = 0;
    p->f1c = 0;
}
