#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 *data_02253B14;
extern u8 data_02240BE8[];
extern void sub_0224544c(void);

void func_ov03_02240C80(void)
{
    if (data_02253B14[0x1d] == 2) {
        sub_0224544c();
    }
    sub_0222f7c8();
    sub_0224ac50(8);
    sub_02233b00(data_02240BE8);
}
