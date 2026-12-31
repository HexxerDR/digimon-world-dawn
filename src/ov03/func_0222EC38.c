#include "types.h"

s32 func_0208450C(s32 a, s32 b, s32 c);
s32 func_02083F04(void);
s32 func_02084650(s32 a, void *b);
void func_0222ECBC(void);
extern s32 data_022524DC[];
extern s32 data_022524B8[];

s32 func_ov03_0222EC38(void)
{
    switch (data_022524DC[0]) {
    case 5:
        if (func_0208450C(0, 0, 0) == 3) {
            break;
        }
        return 0;
    case 7:
        if (func_02083F04() == 3) {
            break;
        }
        return 0;
    case 1:
        if (func_02084650(data_022524B8[0], func_0222ECBC) == 3) {
            break;
        }
        return 0;
    case 0:
    case 2:
    case 3:
    case 4:
    case 6:
    case 8:
    default:
        return 0;
    }
    return 1;
}
