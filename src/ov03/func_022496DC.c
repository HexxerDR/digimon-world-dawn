#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 *data_02253B8C;

void func_ov03_022496DC(u8 *a, u8 *b)
{
    *a = data_02253B8C[0xa90];
    if (data_02253B8C[0xa90] != data_02253B8C[0xa91]) {
        *b = 1;
    } else {
        *b = 0;
    }
    data_02253B8C[0xa91] = data_02253B8C[0xa90];
}
