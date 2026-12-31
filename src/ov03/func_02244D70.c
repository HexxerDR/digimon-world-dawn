#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B54;

void sub_020c33bc(void *, s32);

void func_ov03_02244D70(s32 v)
{
    sub_020c33bc(data_02253B54 + 0x90, v);
}
