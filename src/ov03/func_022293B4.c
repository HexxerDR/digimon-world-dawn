#include "types.h"

// Thumb; stores a new value in a global and, when it changed (and is not -1), passes it to the
// notification hook func_ov03_0222A40C.

extern s32 data_022502AC;
s32 func_ov03_0222A40C(s32 a);

s32 func_ov03_022293B4(s32 x)
{
    if (x == -1) {
        data_022502AC = x;
        return 0;
    }
    if (data_022502AC != x) {
        data_022502AC = x;
        return func_ov03_0222A40C(x);
    }
    return 0;
}
