#include "types.h"
#include "ov03_hb.h"

extern s32 *data_02253B88;
extern u8 data_02248490[];
extern void sub_02006fdc(void);
extern void sub_02248dd8(s32);
extern s32 sub_02011bb0(void *);

s32 func_ov03_02247AA0(void)
{
    if (data_02253B88[0x10] != 1) {
        sub_02006fdc();
    }
    sub_02248dd8(3);
    if (sub_02011bb0(data_02248490) == 2) {
        return 1;
    }
    sub_02248dd8(9);
    return 0;
}
