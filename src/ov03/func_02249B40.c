#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B8C;
void sub_022474ac(void);

s32 func_ov03_02249B40(void)
{
    u8 *p = data_02253B8C;
    if (p[0xa90] != 5) {
        return 0;
    }
    p[0xa90] = 6;
    sub_022474ac();
    return 1;
}
