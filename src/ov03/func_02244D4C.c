#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253b54[];

void sub_020c334c(void *, s32, s32);

void func_ov03_02244D4C(s32 a, s32 b)
{
    sub_020c334c(*(u8 **)data_ov003_02253b54 + 0x90, a, b);
}
