#include "types.h"
#include "ov03_h.h"

void sub_02233ac4(s32, s32 *);
void sub_0222f89c(s32);

void func_ov03_0222FC30(s32 a)
{
    s32 v[2];
    sub_02233ac4(0, v);
    if (v[0] == 1) {
        sub_0222f89c(a);
    }
}
