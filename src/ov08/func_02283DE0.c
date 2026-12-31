#include "types.h"
#include "ov08_x.h"

s32 func_ov08_02283DE0(u8 *p)
{
    switch (p[0x1a]) {
    case 0:
    case 2:
    case 4:
    case 6:
        return 0;
    case 1:
    case 3:
    case 5:
    default:
        return 1;
    }
}
