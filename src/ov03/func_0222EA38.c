#include "types.h"

s32 func_02006B84(void);
void func_02006B98(s32 a);
s32 func_02084544(void);
s32 func_0222EC38(void);
extern s32 data_022524DC[];

s32 func_ov03_0222EA38(void)
{
    s32 r4;

    r4 = func_02006B84();
    if (data_022524DC[0] == 3) {
        if (func_02084544() != 3) {
            func_02006B98(r4);
            return 0;
        }
        data_022524DC[0] = 2;
        func_02006B98(r4);
        return 1;
    }
    if (func_0222EC38() == 1) {
        data_022524DC[0] = 2;
        func_02006B98(r4);
        return 1;
    }
    func_02006B98(r4);
    return 0;
}
