#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253A3C;
void sub_02230c94(s32);
void sub_02244d90(s32);

void func_ov03_02231450(void)
{
    sub_02230c94(data_02253A3C[0x11D] != 1);
    sub_02244d90(1);
}
