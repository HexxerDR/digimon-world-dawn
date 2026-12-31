#include "types.h"
#include "ov03_h.h"

extern u8 data_02248688[];
s32 sub_02011990(void *);
void sub_02248db8(void);

s32 func_ov03_022486B8(void)
{
    if (sub_02011990(data_02248688) == 2) {
        return 1;
    }
    sub_02248db8();
    return 0;
}
