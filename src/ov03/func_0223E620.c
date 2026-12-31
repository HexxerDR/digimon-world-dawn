#include "types.h"
#include "ov03_hb.h"

extern u16 data_02253AF0;
extern u8 data_02253AE4;
extern u8 data_02253AEC;
extern void sub_02244ca8(void);
extern void sub_02233a88(s32, s32 *);

void func_ov03_0223E620(void)
{
    s32 local;
    sub_02244ca8();
    sub_02233a88(0, &local);
    if (local != 0) {
        return;
    }
    data_02253AF0 = 0;
    data_02253AE4 = 0;
    data_02253AEC = 0;
}
