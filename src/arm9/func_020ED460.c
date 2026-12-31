#include "types.h"
#include "arm9_ha.h"

s32 sub_020ed618(void);
s32 sub_020ed658(s32);

s32 func_arm9_020ED460(s32 a)
{
    if (sub_020ed618() != 0) {
        return 0x174;
    }
    if (sub_020ed658(a) != 0) {
        return 0x173;
    }
    return -1;
}
