#include "types.h"
#include "ov07_u.h"

s32 sub_0208117c(void);
s32 sub_0208118c(s32);
s32 sub_0208119c(void);

s32 func_ov07_022935E4(s32 x, s32 y, s32 w, s32 h)
{
    s32 p;
    s16 a;
    s16 b;

    p = sub_0208117c();
    if (p == 0) {
        return 0;
    }
    a = sub_0208118c(p);
    b = sub_0208119c();
    if (x <= a && x + w >= a && y <= b && y + h >= b) {
        return 1;
    }
    return 0;
}
