#include "types.h"
#include "ov03_h.h"

extern u8 data_02253AE4;
extern u8 *data_02253AF4;
extern u8 data_0224FE0C[];
void sub_02243320(s32, s32, s32);

void func_ov03_0223C57C(void)
{
    u8 t = data_0224FE0C[data_02253AE4 - 0xb];
    sub_02243320(*(s32 *)(data_02253AF4 + 0x10), t, t);
}
