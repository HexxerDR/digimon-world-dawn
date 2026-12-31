#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B88;
extern void sub_02248dd8(s32);
extern s32 sub_020131c0(void *);
extern void sub_02248db8(void);

s32 func_ov03_02248628(void)
{
    if (*(s32 *)(data_02253B88 + 0x40) != 6) {
        return 0;
    }
    sub_02248dd8(3);
    if (sub_020131c0(data_02253B88 + 0x1e00) == 2) {
        return 1;
    }
    sub_02248db8();
    return 0;
}
