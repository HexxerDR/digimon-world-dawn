#include "types.h"
#include "ov03_h.h"

void sub_02248dd8(s32);
void sub_02248db8(s32);

void func_ov03_022484C4(u16 *p)
{
    if (p[1] != 0) {
        sub_02248dd8(9);
        sub_02248db8(p[1]);
    } else {
        sub_02248dd8(1);
    }
}
