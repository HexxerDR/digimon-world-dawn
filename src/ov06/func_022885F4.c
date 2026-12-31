#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x34]; s32 f34; } S022885F4;
extern void sub_0202ea00(s32);

void func_ov06_022885F4(S022885F4 *p)
{
    p->f34 = 0;
    sub_0202ea00(0xc4f);
}
