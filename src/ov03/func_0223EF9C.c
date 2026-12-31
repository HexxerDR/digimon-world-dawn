#include "types.h"
#include "ov03_h.h"

extern u8 data_0223EF74[];
s32 sub_0222f858(void);
void sub_02244d2c(void);
void sub_02244d90(s32);
void sub_02233b00(void *);

void func_ov03_0223EF9C(void)
{
    if (sub_0222f858() != 0) {
        return;
    }
    sub_02244d2c();
    sub_02244d90(7);
    sub_02233b00(data_0223EF74);
}
