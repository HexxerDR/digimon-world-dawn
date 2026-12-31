#include "types.h"
#include "ov03_h.h"

s32 sub_0222b2d8(void *);
void sub_02006fdc(void);
void sub_02244568(void *);

void func_ov03_0223463C(void)
{
    u8 buf[0xEC];
    if (sub_0222b2d8(buf) != 1) {
        sub_02006fdc();
    }
    sub_02244568(buf);
}
