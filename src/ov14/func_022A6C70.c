#include "types.h"
#include "ov14_z.h"

s32 func_ov14_022A6C70(void)
{
    s32 p = func_ov14_022A6AF8();
    if (p == 0) {
        return -1;
    }
    return *(s32 *)(p + 0x38);
}
