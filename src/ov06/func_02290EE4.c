#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x20]; s32 f; } S02290dcc;
extern S02290dcc *sub_02290dcc(void);

s32 func_ov06_02290EE4(void)
{
    return sub_02290dcc()->f;
}
