#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B8C;
s32 sub_02248454(void);
void sub_02247aa0(void);

s32 func_ov03_02249188(void)
{
    if (sub_02248454() != 1) {
        return 0;
    }
    sub_02247aa0();
    data_02253B8C[0xa90] = 1;
    return 1;
}
