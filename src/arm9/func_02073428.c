#include "types.h"
#include "arm9_cb.h"

s32 func_arm9_02073428(s16 *r, s32 n)
{
    s32 x = -1;
    s32 y = -1;
    s32 i;

    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        x = (s16)sub_0208118c();
        y = (s16)sub_0208119c();
    }
    for (i = 0; i < n; i++) {
        if (r[i * 4] <= x && r[i * 4] + r[i * 4 + 2] >= x && r[i * 4 + 1] <= y && r[i * 4 + 1] + r[i * 4 + 3] >= y) {
            return 1;
        }
    }
    return 0;
}

