#include "types.h"
#include "ov07_u.h"

s32 sub_0208113c(void);
s32 sub_0208115c(void);
s32 sub_0208118c(void);
s32 sub_0208119c(void);

s32 func_ov07_022A2AA4(s16 *r, s32 n)
{
    s32 x = -1;
    s32 y = -1;
    s32 i;
    s32 k;

    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        x = (s16)sub_0208118c();
        y = (s16)sub_0208119c();
    }
    i = 0;
    if (0 < n) {
        k = 0;
        do {
            if (r[k] <= x) {
                if (r[k] + r[k + 2] >= x) {
                    if (r[k + 1] <= y) {
                        if (r[k + 1] + r[k + 3] >= y) {
                            return 1;
                        }
                    }
                }
            }
            i++;
            k += 4;
        } while (i < n);
    }
    return 0;
}
