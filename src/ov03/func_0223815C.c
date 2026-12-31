#include "types.h"
#include "ov03_h.h"

extern u8 data_02253ABC;
extern u8 data_022383D8[];
void sub_02244d2c(void);
void sub_02244d90(s32);
void sub_02233b00(void *);

void func_ov03_0223815C(void)
{
    sub_02244d2c();
    sub_02244d90(7);
    data_02253ABC = 0;
    sub_02233b00(data_022383D8);
}
