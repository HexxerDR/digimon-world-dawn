#include "types.h"
#include "arm9_ha.h"

u8 *sub_020dbda0(s32, s32);
s32 sub_02006b84(void);
void sub_02006b98(s32);

u8 *func_arm9_020DD308(s32 a, s32 b, s32 c)
{
    s32 v;
    u8 *r;

    v = sub_02006b84();
    r = sub_020dbda0(b, c);
    sub_02006b98(v);
    return r;
}
