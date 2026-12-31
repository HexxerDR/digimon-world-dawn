#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253b3c[];

void sub_0224cc48(s32, s32);
void func_0224BAD4(void *);

void func_ov03_0224342C(void)
{
    sub_0224cc48(1, *(s32 *)*(s32 *)data_ov003_02253b3c);
    func_0224BAD4((void *)data_ov003_02253b3c);
}
