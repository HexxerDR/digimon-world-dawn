#include "types.h"
#include "ov03_h.h"

extern s8 *data_022539E8;

void func_ov03_0222F838(u8 v)
{
    s8 *p = data_022539E8;
    if (p[0x16] == -1) {
        p[0x16] = v;
    }
}
