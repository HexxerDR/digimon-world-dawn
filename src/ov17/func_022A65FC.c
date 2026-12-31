#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
extern s32 D_022A7E00[];

s32 func_ov17_022A65FC(void)
{
    s32 r = sub_02082478(D_022A7E00[1]);
    return *(s32 *)(r + 0x1c);
}
