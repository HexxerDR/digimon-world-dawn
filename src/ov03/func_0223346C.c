#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253A40;
extern u8 data_022323F4[];
void sub_0224a62c(s32);
void sub_0224cc74(s32, void *);

void func_ov03_0223346C(void)
{
    sub_0224a62c(*(s32 *)(data_02253A40 + 0x58));
    sub_0224cc74(*(s32 *)(data_02253A40 + 0x5c), data_022323F4);
}
