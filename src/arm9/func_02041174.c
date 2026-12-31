#include "types.h"
#include "arm9_j.h"

s32 func_arm9_0202EAFC(s32 a);
void sub_02065d04(void);

void func_arm9_02041174(void)
{
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    sub_02065d04();
}
