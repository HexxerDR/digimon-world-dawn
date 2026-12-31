#include "types.h"
#include "arm9_j.h"

s32 func_arm9_0202EAFC(s16 a);
void func_arm9_022034D0(void);

void func_arm9_0203F608(void)
{
    if (func_arm9_0202EAFC(0xc1d) == 0) {
        func_arm9_022034D0();
    }
}
