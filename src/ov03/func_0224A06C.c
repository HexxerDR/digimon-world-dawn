#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B90;
extern void sub_0200eb48(u16);
extern void sub_0200eb28(u16);

s32 func_ov03_0224A06C(s32 unused, s32 kind)
{
    switch (kind) {
    case 9:
        sub_0200eb48(*(u16 *)(data_02253B90 + 0xe4));
        return 0;
    case 10:
        sub_0200eb28(*(u16 *)(data_02253B90 + 0xe4));
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}
