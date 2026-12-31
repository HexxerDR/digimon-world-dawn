#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x20]; s32 f; } S022930e8;
extern S022930e8 *sub_022930e8(void);

s32 func_ov06_022931AC(void)
{
    return sub_022930e8()->f;
}
