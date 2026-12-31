#include "types.h"
extern void func_ov03_02238EF8(void);

extern void sub_02244d90(s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);
extern u16 data_02253AD0;
extern u8 *data_02253AD4;

void func_ov03_02238B9C(void)
{
    s32 r;

    if (data_02253AD0 == 0) {
        if (data_02253AD4[0x59] != 0) {
            return;
        }
        sub_02244d90(9);
        data_02253AD4[0x59] = 1;
        return;
    }
    sub_02244d90(0x13);
    r = sub_0224cd08(0, (void *)func_ov03_02238EF8, 0, 0x78);
    *(s32 *)(data_02253AD4 + 0x38) = r;
}
