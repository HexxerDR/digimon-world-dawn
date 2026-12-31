#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B5C;
void sub_0224cc54(s32, s32);

void func_ov03_02245494(s32 a)
{
    sub_0224cc54(0, a);
    *(s32 *)(data_02253B5C + 0x14) = 0;
}
