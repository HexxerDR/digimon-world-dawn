#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad[0x1c]; s32 f1c; } S022962B0;
extern void sub_0204e848(s32, s32);

void func_ov06_022962B0(S022962B0 *p)
{
    p->f1c = 0;
    sub_0204e848(0, 1);
}
