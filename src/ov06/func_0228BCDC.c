#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x54]; s32 f54; } S0228BBBC;
extern S0228BBBC *sub_0228bbbc(void);

s32 func_ov06_0228BCDC(void)
{
    return sub_0228bbbc()->f54;
}
