#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x34]; s32 f; } S0228fa88;
extern S0228fa88 *sub_0228fa88(void);

s32 func_ov06_0228FB1C(void)
{
    return sub_0228fa88()->f;
}
