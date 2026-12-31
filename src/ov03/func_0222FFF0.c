#include "types.h"
#include "ov03_h.h"

u8 *sub_02244ca8(void);
void sub_02230010(s32);

void func_ov03_0222FFF0(void)
{
    u8 *p = sub_02244ca8();
    sub_02230010(p[0xf4] + 5);
}
