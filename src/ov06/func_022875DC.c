#include "types.h"
#include "ov06_s.h"

s32 func_ov06_022875DC(s32 a, s32 v)
{
    s32 *p = sub_020cd158();
    s32 i;
    if (v == 0) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (v == p[12 + i]) {
            return i;
        }
    }
    return -1;
}
