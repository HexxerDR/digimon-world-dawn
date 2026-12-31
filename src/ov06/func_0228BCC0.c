#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x2c]; s32 f2c; s32 f30; } S0228BBBC;
extern S0228BBBC *sub_0228bbbc(void);

void func_ov06_0228BCC0(s32 a, s32 b)
{
    S0228BBBC *p = sub_0228bbbc();
    p->f2c = a;
    p->f30 = b;
}
