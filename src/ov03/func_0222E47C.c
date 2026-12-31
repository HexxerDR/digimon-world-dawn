#include "types.h"

extern s32 data_022524D0[];
extern s32 data_022524D4[];

s32 func_0222EAA0(void);
s32 func_0222E7A8(void);
void sub_02004b48(s32 v);
s32 func_0208D9F4(void);

void func_ov03_0222E47C(void)
{
    s32 r4;
    s32 r5 = 1;
    s32 r6;
    s32 r;

    if (data_022524D0[0] != 0) {
        if (func_0222EAA0() != 0) {
            r4 = 0;
            r6 = 10;
            for (;;) {
                sub_02004b48(r6);
                r = func_0222E7A8();
                while (r != 0) {
                    switch (r) {
                    case 4:
                    case 5:
                        break;
                    case 0xE:
                        r5 = r4;
                        break;
                    default:
                        r5 = r4;
                        break;
                    }
                    r = func_0222E7A8();
                }
                if (r5 == 0) {
                    break;
                }
            }
        }
        data_022524D0[0] = 0;
    }

    if (data_022524D4[0] != 0) {
        data_022524D4[0] = 0;
        func_0208D9F4();
    }
}
