#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Stores three converted values into the global block at 0x022502B0, then checks a status word and waits on it. */
s32 func_02227F2C(s32 w);
s32 sub_0208da00(void *p);
void sub_02004b48(s32 v);
extern s32 data_022502B0[];
extern s32 data_021f34a0;

s32 func_ov03_02228074(s32 a, s32 b, s32 c) {
    data_022502B0[4] = func_02227F2C(a);
    data_022502B0[5] = func_02227F2C(b);
    data_022502B0[6] = func_02227F2C(c);
    if (sub_0208da00(data_022502B0) < 0) {
        return -1;
    }
    if (data_021f34a0 == 0) {
        do {
            sub_02004b48(100);
        } while (data_021f34a0 == 0);
    }
    return 0;
}
