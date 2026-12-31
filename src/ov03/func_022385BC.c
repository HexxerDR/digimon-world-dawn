#include "types.h"
#include "ov03_hb.h"

extern s32 data_02253AC4;
extern u8 data_02238250[];
extern u8 data_022384C4[];
extern s32 sub_0222f858(void);
extern s32 sub_0224cd08(s32, void *, s32, s32);
extern void sub_02233b00(void *);

void func_ov03_022385BC(void)
{
    if (sub_0222f858() == -2) {
        return;
    }
    data_02253AC4 = sub_0224cd08(1, data_02238250, 0, 0x78);
    sub_02233b00(data_022384C4);
}
