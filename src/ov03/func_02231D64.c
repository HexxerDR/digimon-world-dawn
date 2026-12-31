#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253A3C;
extern u8 data_022305CC[];
void sub_0224a62c(s32);
void sub_0224cc74(s32, void *);

void func_ov03_02231D64(void)
{
    sub_0224a62c(*(s32 *)(data_02253A3C + 0x114));
    sub_0224cc74(*(s32 *)(data_02253A3C + 0x118), data_022305CC);
}
