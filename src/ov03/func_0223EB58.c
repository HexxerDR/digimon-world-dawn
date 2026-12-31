#include "types.h"
#include "ov03_h.h"

extern u8 data_0223EB0C[];
void sub_0223eb54(void);
void sub_0223eb50(void);
s32 sub_022469c4(void);
void sub_02233b00(void *);

void func_ov03_0223EB58(void)
{
    sub_0223eb54();
    sub_0223eb50();
    if (sub_022469c4() != 0) {
        return;
    }
    sub_02233b00(data_0223EB0C);
}
