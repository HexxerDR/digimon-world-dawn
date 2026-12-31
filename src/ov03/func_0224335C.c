#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B3C;
extern void sub_02005ce4(void *, s32);
extern void sub_02003294(void *, s32, s32);

void func_ov03_0224335C(void)
{
    if (data_02253B3C[0x604] == 0) {
        return;
    }
    sub_02005ce4(data_02253B3C + 4, 0x600);
    sub_02003294(data_02253B3C + 4, 0, 0x600);
    data_02253B3C[0x604] = 0;
}
