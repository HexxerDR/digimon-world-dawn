#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x20]; s32 f20; } S02288CD8;
extern S02288CD8 *sub_02288cd8(void);

s32 func_ov06_02288DCC(void)
{
    return sub_02288cd8()->f20;
}
