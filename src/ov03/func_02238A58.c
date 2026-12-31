#include "types.h"
#include "ov03_h.h"

extern u8 data_02239C94[];
s32 sub_022469c4(void);
void sub_0222f7e0(void);
void sub_02243a70(void);
void sub_02233b00(void *);

void func_ov03_02238A58(void)
{
    if (sub_022469c4() != 0) {
        return;
    }
    sub_0222f7e0();
    sub_02243a70();
    sub_02233b00(data_02239C94);
}
