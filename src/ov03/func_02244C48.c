#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B50;
void sub_020075bc(void *, void *, s32);

void func_ov03_02244C48(void *dst)
{
    sub_020075bc(dst, data_02253B50 + 0x440, 0x20);
    data_02253B50[0x4e7] = 0;
}
