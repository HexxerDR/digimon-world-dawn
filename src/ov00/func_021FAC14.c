#include "types.h"
#include "ov00_t.h"

extern s32 func_ov00_021FAC88(void);
extern s32 func_ov00_021FA95C(s32);
extern s32 func_0202EAFC(s16);

s32 func_ov00_021FAC14(void)
{
    u8 *p;
    if (func_ov00_021FAC88() == -1) return 0;
    p = (u8 *)func_ov00_021FA95C(func_ov00_021FAC88());
    if (func_0202EAFC(*(s16 *)(p + 0x2e)) != 0 && func_0202EAFC(*(s16 *)(p + 0x30)) == 0) return 1;
    return 0;
}
