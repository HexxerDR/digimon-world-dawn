#include "types.h"
#include "ov14_z.h"

BOOL func_ov14_022A6378(s32 param, s32 mode)
{
    switch (mode) {
    case 0:
    default:
        return 1;
    case 1:
        if (param == 0) {
            return 1;
        }
        break;
    case 2:
        if (param == 1) {
            return 1;
        }
        break;
    case 3:
        if (param == 2) {
            return 1;
        }
        break;
    case 4:
        if (param == 3) {
            return 1;
        }
        break;
    }
    return 0;
}
