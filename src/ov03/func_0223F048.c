#include "types.h"
#include "ov03_h.h"

extern u8 data_0223F020[];
s32 sub_0222f858(void);
void sub_0222f7e0(void);
void sub_02233b00(void *);

void func_ov03_0223F048(void)
{
    if (sub_0222f858() == -2) {
        return;
    }
    sub_0222f7e0();
    sub_02233b00(data_0223F020);
}
