#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B5C;

BOOL func_ov03_02244F18(void)
{
    if (data_02253B5C == NULL) {
        return TRUE;
    }
    return data_02253B5C[0x18] == 0;
}
