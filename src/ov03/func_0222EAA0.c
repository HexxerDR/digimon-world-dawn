#include "types.h"

s32 func_02006B84(void);
void func_02006B98(s32 a);
s32 func_02083F04(void);
extern s32 data_022524DC[];

s32 func_ov03_0222EAA0(void)
{
    s32 r;

    r = func_02006B84();
    if (data_022524DC[0] == 7) {
        if (func_02083F04() == 3) {
            data_022524DC[0] = 4;
            func_02006B98(r);
            return 1;
        }
    }
    func_02006B98(r);
    return 0;
}
