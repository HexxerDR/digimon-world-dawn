#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02240BE8[];
extern s32 sub_02245344(void);

void func_ov03_02240F38(void)
{
    if (sub_0222f858() == -2) {
        return;
    }
    if (sub_02245344() == 1) {
        return;
    }
    sub_0222f7e0();
    sub_02233b00(&data_02240BE8[0x334]);
}
