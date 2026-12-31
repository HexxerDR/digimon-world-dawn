#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x50]; s32 f50; } S0228BBBC;
extern S0228BBBC *sub_0228bbbc(void);

s32 func_ov06_0228BD68(void)
{
    return sub_0228bbbc()->f50;
}
