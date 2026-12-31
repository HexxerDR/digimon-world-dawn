#include "types.h"
#include "arm9_ha.h"

s32 sub_02011990(void *);
void sub_020da2f8(s32);
void func_arm9_020DA928(u16 *);

s32 func_arm9_020DA900(void)
{
    s32 r = sub_02011990((void *)func_arm9_020DA928);
    if (r != 2) {
        sub_020da2f8(r);
        return 0;
    }
    return 1;
}
