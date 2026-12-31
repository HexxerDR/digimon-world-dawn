#include "types.h"
#include "arm9_ca.h"

extern s32 func_arm9_0202EAFC(s16);

s32 func_arm9_020541F8(s16 param_1, s32 param_2, s16 param_3, s32 param_4) {
    s32 ret;

    if (param_1 == 0xc80 && param_3 == 0xc80) {
        return 1;
    }
    if (param_3 == 0xc80 && param_1 != 0xc80) {
        ret = func_arm9_0202EAFC(param_1);
        if (param_2 == ret) {
            return 1;
        }
    } else if (param_1 == 0xc80 && param_3 != 0xc80) {
        ret = func_arm9_0202EAFC(param_3);
        if (param_4 == ret) {
            return 1;
        }
    } else {
        ret = func_arm9_0202EAFC(param_1);
        if (param_2 == ret) {
            ret = func_arm9_0202EAFC(param_3);
            if (param_4 == ret) {
                return 1;
            }
        }
    }
    return 0;
}
