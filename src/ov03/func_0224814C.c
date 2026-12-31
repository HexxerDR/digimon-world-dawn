#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B88;
extern void (*data_02253B84)(s32, void *, s32);
extern u8 data_022513B0[];
extern void sub_02006fdc(void);
extern void sub_02248dd8(s32);
extern u16 sub_02248054(u16);

u16 func_ov03_0224814C(void)
{
    if (*(s32 *)(data_02253B88 + 0x40) != 7) {
        sub_02006fdc();
    }
    sub_02248dd8(1);
    *(u16 *)(data_02253B88 + 0x5c) = sub_02248054(*(u16 *)(data_02253B88 + 0x60));
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, data_022513B0, *(u16 *)(data_02253B88 + 0x5c));
    }
    return *(u16 *)(data_02253B88 + 0x5c);
}
