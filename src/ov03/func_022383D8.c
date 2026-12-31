#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern s32 data_02253AC4;
extern u8 data_022381EC[];

void func_ov03_022383D8(void)
{
    sub_0222f7c8();
    if (data_02253AC4 != 0) {
        sub_0224cc48(1, data_02253AC4);
    }
    sub_0224ac50(8);
    sub_02233b00(&data_022381EC[0x17c]);
}
