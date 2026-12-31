#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x11c]; u32 f11c; } S02032AE4;
extern S02032AE4 *sub_02032ae4(s32);

void func_ov06_022877DC(s32 a, u32 bits)
{
    sub_02032ae4(a)->f11c |= bits;
}
