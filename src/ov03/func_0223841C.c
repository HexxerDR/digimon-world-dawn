#include "types.h"
#include "ov03_hb.h"

extern s32 data_02253AC4;
extern u8 data_0223815C[];
extern s32 sub_0222f858(void);
extern void sub_0224cc54(s32, s32);
extern void sub_0222f7c8(void);
extern void sub_02233b00(void *);

void func_ov03_0223841C(void)
{
    if (sub_0222f858() != 0) {
        return;
    }
    if (data_02253AC4 == 0) {
        return;
    }
    sub_0224cc54(1, data_02253AC4);
    data_02253AC4 = 0;
    sub_0222f7c8();
    sub_02233b00(data_0223815C);
}
