#include "types.h"
#include "arm9_ha.h"

void func_arm9_020D11C4(s32 a, u16 b, u16 c)
{
    if (a != 0) {
        sub_02066dcc(b, c);
        return;
    }
    sub_02066e84(b, c);
}
