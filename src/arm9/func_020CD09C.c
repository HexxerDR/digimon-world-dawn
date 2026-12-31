#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212CF30[];
extern u8 g_arm9_0212CF32[];
s32 func_arm9_020CD09C(s32 i, s16 *out)
{
    out[0] = *(s16 *)(g_arm9_0212CF30 + i * 0x5c);
    out[1] = *(s16 *)(g_arm9_0212CF32 + i * 0x5c);
    return 1;
}
