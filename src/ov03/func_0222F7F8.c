#include "types.h"
#include "ov03_h.h"

extern u8 *data_022539E8;

BOOL func_ov03_0222F7F8(void)
{
    if (data_022539E8 == NULL) {
        return TRUE;
    }
    return data_022539E8[0x19] == 0;
}
