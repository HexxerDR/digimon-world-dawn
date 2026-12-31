#include "types.h"

s32 func_0222EA38(void);
s32 func_0222E7A8(void);
void func_02004B48(s32 a);
extern s32 data_02252504[];
extern void (*data_022524BC)(s32);

s32 func_ov03_0222E638(void)
{
    s32 r4;
    s32 r5;
    s32 r0;

    r5 = 1;
    if (func_0222EA38() != 0) {
        r4 = 0;
        do {
            func_02004B48(10);
            r0 = func_0222E7A8();
            while (r0 != 0) {
                switch (r0) {
                case 4:
                case 5:
                    break;
                case 0x14:
                    r5 = r4;
                    break;
                default:
                    r5 = r4;
                    break;
                }
                r0 = func_0222E7A8();
            }
        } while (r5 != 0);
    }
    if (data_02252504[0] != 0) {
        data_022524BC(data_02252504[0]);
        data_02252504[0] = 0;
    }
    return 1;
}
