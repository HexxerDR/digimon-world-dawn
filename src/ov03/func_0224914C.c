#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B8C;
s32 sub_02246d98(s32);
s32 sub_02246e58(void);

s32 func_ov03_0224914C(s32 a)
{
    s32 i = sub_02246d98(a + 10);
    if (i == 0) {
        return 0;
    }
    *(s32 *)(data_02253B8C + (i - 1) * 4 + 0xaa0) = sub_02246e58();
    return 1;
}
