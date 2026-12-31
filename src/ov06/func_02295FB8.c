#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x28]; s32 f; } S02082478;
extern S02082478 *sub_02082478(void);

s32 func_ov06_02295FB8(void)
{
    return sub_02082478()->f;
}
