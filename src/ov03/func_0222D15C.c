#include "types.h"

s32 func_0222D19C(void);
void func_0222E47C(void);
void sub_0222b2bc(void);

extern s32 data_02252528[];
extern s32 data_022524E8[];
extern s32 data_02250358[];

void func_ov03_0222D15C(void)
{
    s32 r;

    r = func_0222D19C();
    data_02252528[0] = r;
    func_0222E47C();
    if (r == 1) {
        data_022524E8[0] = 6;
    } else {
        data_022524E8[0] = 7;
    }
    data_02250358[0] = -1;
    sub_0222b2bc();
}
