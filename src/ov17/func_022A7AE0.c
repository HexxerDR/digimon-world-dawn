#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
extern s32 D_022A7E00[];

s32 func_ov17_022A7AE0(void)
{
    s32 r;
    s32 res = -1;
    if (D_022A7E00[2] != 0) {
        r = sub_02082478(D_022A7E00[2]);
        if (*(s32 *)(r + 0x1c) == 500) {
            res = *(s32 *)(r + 0x54);
        }
    }
    return res;
}
