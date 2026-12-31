#include "types.h"

extern s32 sub_02083c74(void);
extern void sub_02084888(void);
extern void sub_02084544(void);
extern void sub_0208429c(void);
extern void sub_02083f04(void);
extern void sub_02083ca8(void);
extern void sub_02093b0c(s32);

s32 func_arm9_02094E20(void)
{
    switch (sub_02083c74()) {
    case 0:
        return 1;
    case 1:
        sub_02084888();
        break;
    case 2:
    case 4:
    case 5:
    case 7:
    case 8:
    case 10:
        break;
    case 3:
        sub_02084544();
        break;
    case 6:
        sub_0208429c();
        break;
    case 9:
        sub_02083f04();
        break;
    case 12:
        sub_02083ca8();
        break;
    case 11:
        sub_02093b0c(0);
        return -1;
    default:
        break;
    }
    return 0;
}
