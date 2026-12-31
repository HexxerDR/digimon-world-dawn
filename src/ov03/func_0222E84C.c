#include "types.h"

void func_02005B98(u8 *a);
void func_02005B28(u8 *a);
extern u8 data_0225256C[];
extern s32 (*data_022524B4)(s32 a);

s32 func_ov03_0222E84C(s32 unused, s32 n)
{
    s32 r;

    if (n > 0) {
        func_02005B98(data_0225256C);
        r = data_022524B4(n);
        func_02005B28(data_0225256C);
        return r;
    }
    return 0;
}
