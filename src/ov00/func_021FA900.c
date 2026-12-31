#include "types.h"
#include "ov00_t.h"

extern s32 func_ov00_021FAC88(void);
extern s32 func_ov00_021FA95C(s32);
extern s32 sub_02204ab8(void);
extern s16 *sub_020ce81c(u16);
extern s32 Rand(s32);

s32 func_ov00_021FA900(void)
{
    s8 *p;
    p = (s8 *)func_ov00_021FA95C(func_ov00_021FAC88());
    if (p == 0) {
        return Rand(*sub_020ce81c(sub_02204ab8())) + 1;
    }
    if (Rand(100) < p[6]) return 1;
    return Rand(p[7]) + 1;
}
