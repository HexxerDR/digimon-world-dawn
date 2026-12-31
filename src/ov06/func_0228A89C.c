#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x2c]; s32 f2c; } S0228A2B0;
extern S0228A2B0 *sub_0228a2b0(void);

void func_ov06_0228A89C(void)
{
    sub_0228a2b0()->f2c = 0;
}
