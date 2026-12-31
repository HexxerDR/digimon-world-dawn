#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253A40;

void func_ov03_02233430(u8 v)
{
    data_02253A40[0x67] = v;
}
