#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B88;
extern void (*data_02253B84)(s32, void *);
extern u8 data_02251300[];
extern u8 data_02251330[];
extern s32 sub_02012b70(void *, s32, void *);
extern void sub_02248db8(s32);

s32 func_ov03_02247C74(s32 a)
{
    u8 *p;
    s32 r;
    p = data_02253B88;
    r = sub_02012b70(p + 0x13e0, a, p + 0x1c00);
    if (r == 7) {
        if (data_02253B84 != 0) {
            data_02253B84(0x8000000, data_02251300);
        }
        return 0;
    }
    if (r == 5) {
        if (data_02253B84 != 0) {
            data_02253B84(0x8000000, data_02251330);
        }
        sub_02248db8(r);
        return 0;
    }
    if (r == 0) {
        return 1;
    }
    sub_02248db8(r);
    return 0;
}
