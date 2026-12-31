#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B88;
extern u8 data_02247EF0[];
extern void sub_02248dd8(s32);
extern s32 sub_02011c38(void *, void *, s32);
extern void sub_02248db8(void);

s32 func_ov03_02247F50(void)
{
    sub_02248dd8(3);
    if (sub_02011c38(data_02253B88 + 0x80, data_02247EF0, 2) == 2) {
        return 1;
    }
    sub_02248db8();
    sub_02248dd8(10);
    return 0;
}

