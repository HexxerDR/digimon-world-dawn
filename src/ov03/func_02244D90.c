#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B54;

void sub_020c544c(void *, s32, s32);

void func_ov03_02244D90(s32 a)
{
    sub_020c544c(data_02253B54 + 0x90, 0, a);
}
