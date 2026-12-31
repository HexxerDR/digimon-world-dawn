#include "types.h"
#include "arm9_cb.h"

BOOL func_arm9_020D5C00(void)
{
    if (sub_0203eba0() == 0x270f) {
        if (sub_020e76a4() == 1) {
            return 1;
        }
        return 0;
    }
    return sub_020e76a4() == 1;
}
