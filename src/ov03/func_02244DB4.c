#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253b54[];

void sub_0224cc54(s32, s32);
void func_0224BAD4(void *);

void func_ov03_02244DB4(void)
{
    sub_0224cc54(0, *(s32 *)(*(s32 *)data_ov003_02253b54 + 0x98));
    func_0224BAD4((void *)data_ov003_02253b54);
}
