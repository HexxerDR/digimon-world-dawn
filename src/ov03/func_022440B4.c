#include "types.h"
#include "ov03_h.h"

extern s32 data_02253B4C;
s32 sub_020110c0(void);
void func_0224BAD4(void *);

void func_ov03_022440B4(void)
{
    if (data_02253B4C == 0) {
        return;
    }
    while (sub_020110c0() != 0x8000) {
    }
    func_0224BAD4(&data_02253B4C);
}
