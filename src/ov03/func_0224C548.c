#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253BD0;
void sub_0224cc48(s32, s32);
void func_0224BAD4(void *);

void func_ov03_0224C548(void)
{
    sub_0224cc48(1, *(s32 *)(data_02253BD0 + 0x808));
    func_0224BAD4(&data_02253BD0);
}
