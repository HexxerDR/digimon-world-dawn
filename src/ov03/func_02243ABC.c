#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B48;
void sub_0224cc48(s32, s32);
void sub_0224a62c(s32);
void func_0224BAD4(void *);

void func_ov03_02243ABC(void)
{
    sub_0224cc48(0, *(s32 *)(data_02253B48 + 0xc));
    sub_0224a62c(*(s32 *)data_02253B48);
    func_0224BAD4(&data_02253B48);
}
