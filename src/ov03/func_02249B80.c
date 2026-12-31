#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B8C;
extern void sub_02249be0(void);
extern void sub_02247fd4(void);

s32 func_ov03_02249B80(void)
{
    u8 v = data_02253B8C[0xa90];
    if (v == 1 || v == 0x1a || v == 0x1d) {
        sub_02249be0();
        sub_02247fd4();
        data_02253B8C[0xa90] = 2;
        return 1;
    }
    return 0;
}
