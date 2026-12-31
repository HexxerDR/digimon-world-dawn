#include "types.h"
#include "ov03_hb.h"

extern void sub_02233ac4(s32 *, s32);
extern void sub_02245904(s32);
extern void sub_02245364(s32);

void func_ov03_0222FC68(s32 a)
{
    s32 v[2];
    sub_02233ac4(v, 0);
    if (v[0] == 1) {
        sub_02245904(a);
    } else if (v[0] == 2) {
        sub_02245364(a);
    }
}
