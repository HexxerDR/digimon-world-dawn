#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253AF4;
u8 *sub_02244ca8(void);
void sub_02244c80(s32);
void sub_0223d8d0(void);

void func_ov03_0223DFDC(s32 a)
{
    u8 *p = sub_02244ca8();
    if (p[0xF6] != a) {
        data_02253AF4[0x43] = a;
        sub_02244c80(a);
        sub_0223d8d0();
    }
}
